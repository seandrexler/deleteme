#include <iostream>
#include <fstream>
#include <memory>
#include <cstring>
#include <chrono>
#include <ctime>
#include <unistd.h>

#include "breakermodule.pb.h"
#include "switchmodule.pb.h"

#include "rapidjson/document.h"
#include <natsClient.h>
#include <sstream>
#include <vector>

////////////////////////////////////////
///////////////// ENUMS ////////////////
////////////////////////////////////////
enum DevFamily {
    DevFamily_Begin = 0,
    DevFamily_Breaker = DevFamily_Begin,
    DevFamily_Switch,
    DevFamily_End
};

static std::string DEVICES[] = {
    "Breaker",
    "Switch"
};

////////////////////////////////////////////////////////////
///////////////////////// VARIABLES ////////////////////////
////////////////////////////////////////////////////////////
std::shared_ptr<oes::NatsClient> _nats;
std::string _natsAddress = "";

////////////////////////////////////////////////////////////
///////////////////////// FUNCTIONS ////////////////////////
////////////////////////////////////////////////////////////
void readCommandLineArgs(int argc, char **argv)
{
    for (int i = 0; i < argc; i++)
    {
        if (std::strcmp(argv[i], "-nats") == 0 && i+1 < argc)
        {
            _natsAddress = std::string(argv[++i]);
        }
    }
}

void updateVariables()
{
    if (_natsAddress == "")
    {
        _natsAddress = oes::NatsClient::generateLocalConnectionString();
    }
}

void createNatsClient()
{
    // create the nats interface.
    _nats = std::make_shared<oes::NatsClient>(_natsAddress);
    auto status = _nats->initialize();
    if (status != NATS_OK)
    {
        std::cout<< "COULD NOT CONNECT TO THE NATS SERVER AT: " << _natsAddress << "\n";
        _nats->destroy();
        _nats = nullptr;
    }
}

int getDevFamily()
{
    int ret = DevFamily_End;
    while (ret < DevFamily_Begin || ret >= DevFamily_End)
    {
        std::cout<< "Select device family:\n";
        for (int i = DevFamily_Begin; i < DevFamily_End; i++)
        {
            std::cout<< "\t" << i << ") " << DEVICES[i] << "\n";
        }
        std::cout<< "\n\tSelection: ";
            
        std::cin>> ret;
        if (ret < DevFamily_Begin || ret >= DevFamily_End)
        {
            std::cout<< "Invalid entry\n\n";
        }
    }

    return ret;
}

std::string getMrid(int devFamily)
{
    // quick outs.
    switch (devFamily)
    {
        case DevFamily_Breaker:
            return "62d73f75-5c66-420d-81af-4267585c3e1e";
            break;

        default:
            break;
    }
    
    // populate available mrids.
    std::vector<std::string> mrids;
    std::string ret = "";
    switch (devFamily)
    {
        case DevFamily_Switch:
            mrids.push_back("925f712b-9151-4293-8569-6d7756671791");
            mrids.push_back("b1723127-44cb-4df5-87d7-b794519a7943");
            break;

        default:
            return ret;
    }

    while (ret == "")
    {
        int selection = 0;
        std::cout<< "\nSelect one of the following:\n";
        for (int i = 0; i < mrids.size(); i++)
        {
            std::cout<< "\t" << i << ") " << mrids[i] << "\n";
        }
        std::cout<< "\n\tSelection: ";

        std::cin>> selection;
        if (selection >= 0 && selection < mrids.size())
        {
            ret = mrids[selection];
        }
    }

    return ret;
}

void sendMessage(int devFamily, std::string mrid)
{
    int closedInput = -1;
    while (closedInput < 0 || closedInput > 1)
    {
        std::cout<< "\nSet open or closed:\n"
            << "\t0) Open\n"
            << "\t1) Closed\n"
            << "\n\tSelection: ";
            
        std::cin>> closedInput;
        if (closedInput < 0 || closedInput > 1)
        {
            std::cout<< "Invalid entry\n\n";
        }
    }
    bool closed = closedInput == 1;

    // create the message
    std::unique_ptr<google::protobuf::Message> message;
    commonmodule::MessageInfo *messageInfo;
    commonmodule::ConductingEquipment *conductingEquipment;
    std::string topicPrefix = "";
    if (devFamily == DevFamily_Breaker)
    {
        topicPrefix = "openfmb.breakermodule.BreakerDiscreteControlProfile";

        message = std::make_unique<breakermodule::BreakerDiscreteControlProfile>();
        auto profile = (breakermodule::BreakerDiscreteControlProfile *)message.get();

        conductingEquipment = profile->mutable_breaker()->mutable_conductingequipment();

        messageInfo = profile->mutable_controlmessageinfo()->mutable_messageinfo();

        profile->mutable_breakerdiscretecontrol()->mutable_breakerdiscretecontrolxcbr()->mutable_pos()->set_ctlval(closed);
    }
    else if (devFamily == DevFamily_Switch)
    {
        topicPrefix = "openfmb.switchmodule.SwitchDiscreteControlProfile";

        message = std::make_unique<switchmodule::SwitchDiscreteControlProfile>();
        auto profile = (switchmodule::SwitchDiscreteControlProfile *)message.get();

        conductingEquipment = profile->mutable_protectedswitch()->mutable_conductingequipment();

        messageInfo = profile->mutable_controlmessageinfo()->mutable_messageinfo();

        profile->mutable_switchdiscretecontrol()->mutable_switchdiscretecontrolxswi()->mutable_pos()->set_ctlval(closed);
    }

    // set values in conducting equipment.
    conductingEquipment->set_mrid(mrid);

    // populate the message info.
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    auto s = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    auto ts = messageInfo->mutable_messagetimestamp();
    ts->set_seconds(s);
    ts->set_fraction((( ns / (1000000000)) * (2 ^ 32)));
    messageInfo->mutable_identifiedobject()->mutable_mrid()->set_value("1f537702-8211-4dae-be2a-d014bf11a2b2");

    // get the topic that will need to be sent.
    std::ostringstream ss;
    ss<< topicPrefix << "." << mrid;

    // send the message.
    auto size = message->ByteSize();
    std::unique_ptr<char[]> data(new char[size]);
    message->SerializeToArray(&data[0], size);
    auto status = _nats->publishMessage(ss.str(), data.get(), size);

    // verify that the data sent was handled appropriately.
    if (status != NATS_OK)
    {
        std::cout<< "Bad status: " << status << "\n\n";
    }
}

////////////////////////////////////////
///////////////// MAIN /////////////////
////////////////////////////////////////
int main(int argc, char **argv)
{
    readCommandLineArgs(argc, argv);

    updateVariables();

    createNatsClient();
    if (_nats == nullptr)
    {
        std::cout<< "Unable to connect to nats.\n";
        return -1;
    }

    auto devFamily = getDevFamily();
    auto mrid = getMrid(devFamily);
    sendMessage(devFamily, mrid);

    _nats->destroy();
    return 0;
}
