// SPDX-FileCopyrightText: Copyright 2021 yuzu Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#include <catch2/catch_test_macros.hpp>

#include "core/internal_network/network.h"
#include "core/internal_network/sockets.h"

TEST_CASE("Network::Errors", "[core]") {
    Network::NetworkInstance network_instance; // initialize network

    Network::Socket socks[2];
    for (Network::Socket& sock : socks) {
        REQUIRE(sock.Initialize(Network::Domain::INET, Network::Type::STREAM,
                                Network::Protocol::TCP) == Network::Errno::SUCCESS);
    }

    Network::SockAddrIn addr{
        Network::Domain::INET,
        {127, 0, 0, 1},
        1, // hopefully nobody running this test has something listening on port 1
    };
    REQUIRE(socks[0].Connect(addr) == Network::Errno::CONNREFUSED);

    std::vector<u8> message{1, 2, 3, 4};
    REQUIRE(socks[1].Recv(0, message).second == Network::Errno::NOTCONN);
}

TEST_CASE("Network::NonBlockingConnectAndIpProtocol", "[core]") {
    Network::NetworkInstance network_instance;

    auto addr_info = Network::GetAddressInfo("127.0.0.1", "80");
    REQUIRE(std::holds_alternative<std::vector<Network::AddrInfo>>(addr_info));
    REQUIRE_FALSE(std::get<std::vector<Network::AddrInfo>>(addr_info).empty());

    Network::Socket listener;
    REQUIRE(listener.Initialize(Network::Domain::INET, Network::Type::STREAM,
                                Network::Protocol::IP) == Network::Errno::SUCCESS);
    REQUIRE(listener.Bind(Network::SockAddrIn{
                Network::Domain::INET,
                {127, 0, 0, 1},
                0,
            }) == Network::Errno::SUCCESS);
    REQUIRE(listener.Listen(4) == Network::Errno::SUCCESS);

    const auto [bound_addr, name_err] = listener.GetSockName();
    REQUIRE(name_err == Network::Errno::SUCCESS);
    REQUIRE(bound_addr.portno != 0);

    Network::Socket client;
    REQUIRE(client.Initialize(Network::Domain::INET, Network::Type::STREAM,
                              Network::Protocol::TCP) == Network::Errno::SUCCESS);
    REQUIRE(client.SetNonBlock(true) == Network::Errno::SUCCESS);

    const Network::Errno connect_err = client.Connect(Network::SockAddrIn{
        Network::Domain::INET,
        {127, 0, 0, 1},
        bound_addr.portno,
    });
    REQUIRE(connect_err != Network::Errno::AGAIN);
    REQUIRE((connect_err == Network::Errno::SUCCESS ||
             connect_err == Network::Errno::INPROGRESS));

    if (connect_err == Network::Errno::INPROGRESS) {
        std::vector<Network::PollFD> pollfds{{&client, Network::PollEvents::Out, {}}};
        const auto [ready, poll_err] = Network::Poll(pollfds, 2000);
        REQUIRE(poll_err == Network::Errno::SUCCESS);
        REQUIRE(ready == 1);
        const auto [pending, getsockopt_err] = client.GetPendingError();
        REQUIRE(getsockopt_err == Network::Errno::SUCCESS);
        REQUIRE(pending == Network::Errno::SUCCESS);
    }
}
