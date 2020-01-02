#include <iostream>
#include <fstream>
#include <memory>
#include <cstring>
#include <chrono>
#include <ctime>
#include <unistd.h>

#include "breakermodule.pb.h"

#include "rapidjson/document.h"
#include <natsClient.h>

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

void sendCommand()
{
    int devFamily = 0;
    while (devFamily < 1 || devFamily > 2)
    {
        std::cout<< "Select device family:\n"
            << "\t1) Breaker\n"
            << "\t2) Exit\n\n"
            << "\tSelection: ";
            
        std::cin>> devFamily;
        if (devFamily < 1 || devFamily > 2)
        {
            std::cout<< "Invalid entry\n\n";
        }
    }

    // quit out.
    if (devFamily == 2)
    {
        return;
    }

    int closedInput = -1;
    while (closedInput < 0 || closedInput > 1)
    {
        std::cout<< "\nSet open or closed:\n"
            << "\t0) Open\n"
            << "\t1) Closed\n\n"
            << "\tSelection: ";
            
        std::cin>> closedInput;
        if (closedInput < 0 || closedInput > 1)
        {
            std::cout<< "Invalid entry\n\n";
        }
    }
    bool closed = closedInput == 1;

    if (devFamily == 1) // breaker
    {
        std::unique_ptr<google::protobuf::Message> message = std::make_unique<breakermodule::BreakerDiscreteControlProfile>();
        auto profile = (breakermodule::BreakerDiscreteControlProfile *)message.get();

        profile->mutable_breakerdiscretecontrol()->mutable_breakerdiscretecontrolxcbr()->mutable_pos()->set_ctlval(closed);

        auto ceModule = profile->mutable_breaker()->mutable_conductingequipment();
        ceModule->set_mrid("62d73f75-5c66-420d-81af-4267585c3e1e");
        ceModule->mutable_namedobject()->mutable_name()->set_value("dtech_breaker");

        auto miModule = profile->mutable_controlmessageinfo()->mutable_messageinfo();

        // set the time.
        auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        auto s = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        auto ts = miModule->mutable_messagetimestamp();
        ts->set_seconds(s);
        ts->set_fraction((( ns / (1000000000)) * (2 ^ 32)));

        // set the mRid of the identified object.
        miModule->mutable_identifiedobject()->mutable_mrid()->set_value("1f537702-8211-4dae-be2a-d014bf11a2b2");

        // send the message.
        auto size = message->ByteSize();
        std::unique_ptr<char[]> data(new char[size]);
        message->SerializeToArray(&data[0], size);
        auto status = _nats->publishMessage("openfmb.breakermodule.BreakerDiscreteControlProfile.62d73f75-5c66-420d-81af-4267585c3e1e", data.get(), size);

        if (status != NATS_OK)
        {
            std::cout<< "Bad status: " << status << "\n\n";
        }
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

    sendCommand();

    _nats->destroy();
    return 0;
}