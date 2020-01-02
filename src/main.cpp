#include <iostream>
#include <fstream>
#include <memory>
#include <cstring>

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

std::cout<< "GETTING TO HERE\n\n";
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
        return -1;
    }

    sendCommand();

    _nats->destroy();
    return 0;
}