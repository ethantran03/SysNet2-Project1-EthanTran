#include <pcap.h>
#include <iostream>

int main()
{
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_if_t* alldevs = nullptr;

    if (pcap_findalldevs(&alldevs, errbuf) == -1)
    {
        std::cerr << errbuf << std::endl;
        return 1;
    }

    for (pcap_if_t* dev = alldevs; dev != nullptr; dev = dev->next)
    {
        std::cout << "Device Name: " << dev->name << std::endl;

        if (dev->description)
            std::cout << "Description: " << dev->description << std::endl;
        else
            std::cout << "Description: No description available" << std::endl;

        std::cout << std::endl;
    }

    pcap_freealldevs(alldevs);
    return 0;
}
