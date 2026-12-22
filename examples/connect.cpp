#include <enet/enet.h>

#include <cstdio>
#include <cstdlib>

namespace
{
    bool parse_port(const char *text, enet_uint16 &port)
    {
        char *end = NULL;
        const unsigned long value = std::strtoul(text, &end, 10);
        if (text[0] == '\0' || end == text || *end != '\0' || value == 0 || value > 65535)
            return false;

        port = static_cast<enet_uint16>(value);
        return true;
    }
}

int main(int argc, char **argv)
{
    if (argc != 3 && argc != 5 && argc != 7)
    {
        std::fprintf(stderr,
            "Usage: enet_connect <server-host> <server-port> "
            "[socks5-host socks5-port [username password]]\n");
        return 2;
    }

    enet_uint16 serverPort = 0;
    enet_uint16 proxyPort = 0;
    if (!parse_port(argv[2], serverPort) ||
        ((argc == 5 || argc == 7) && !parse_port(argv[4], proxyPort)))
    {
        std::fprintf(stderr, "Ports must be in the range 1..65535.\n");
        return 2;
    }

    if (enet_initialize() != 0)
    {
        std::fprintf(stderr, "Could not initialize ENet.\n");
        return 1;
    }

    int result = 1;
    ENetHost *host = enet_host_create(NULL, 1, 2, 0, 0);
    if (host == NULL)
    {
        std::fprintf(stderr, "Could not create ENet host.\n");
        enet_deinitialize();
        return 1;
    }

    if ((argc == 5 || argc == 7) &&
        enet_host_set_socks5_proxy(host, argv[3], proxyPort,
            argc == 7 ? argv[5] : NULL,
            argc == 7 ? argv[6] : NULL) != 0)
    {
        std::fprintf(stderr, "Could not configure SOCKS5 proxy.\n");
        enet_host_destroy(host);
        enet_deinitialize();
        return 2;
    }

    ENetAddress address = {};
    if (enet_address_set_host(&address, argv[1]) != 0)
    {
        std::fprintf(stderr, "Could not resolve server host: %s\n", argv[1]);
        enet_host_destroy(host);
        enet_deinitialize();
        return 2;
    }
    address.port = serverPort;

    ENetPeer *peer = enet_host_connect(host, &address, 2, 0);
    if (peer == NULL)
    {
        std::fprintf(stderr, "Could not begin ENet connection.\n");
        enet_host_destroy(host);
        enet_deinitialize();
        return 1;
    }

    ENetEvent event = {};
    while (enet_host_service(host, &event, 1000) >= 0)
    {
        if (event.type == ENET_EVENT_TYPE_CONNECT)
        {
            std::puts("ENet connection established.");
            result = 0;
            break;
        }
        if (event.type == ENET_EVENT_TYPE_RECEIVE)
        {
            enet_packet_destroy(event.packet);
        }
        else if (event.type == ENET_EVENT_TYPE_DISCONNECT)
        {
            std::puts("ENet connection was rejected or disconnected.");
            break;
        }
    }

    if (peer->state != ENET_PEER_STATE_CONNECTED)
        enet_peer_reset(peer);
    enet_host_destroy(host);
    enet_deinitialize();
    return result;
}
