#include "../includes/server.hpp"
#include <exception>
#include <iostream>
#include <csignal>
#include <cstdlib>
#include <string>

static void handleSignal(int) { g_running = 0; }

static bool parsePort(char *s, int &port) {
    std::string str(s);
    if (str.empty() || str.size() > 5)
        return false;
    for (size_t i = 0; i < str.size(); i++)
        if (str[i] < '0' || str[i] > '9')
            return false;
    long v = std::strtol(s, NULL, 10);
    if (v < 1 || v > 65535)
        return false;
    port = v;
    return true;
}

int main(int ac, char **av) {
    if (ac != 3) {
        std::cerr << "Usage: ./ircserv <port> <password>" << std::endl;
        return 1;
    }

    int port = 0;
    if (!parsePort(av[1], port)) {
        std::cerr << "Error: invalid port (1-65535)" << std::endl;
        return 1;
    }

    std::string password = av[2];
    if (password.empty() || password.find_first_of(" \r\n\t") != std::string::npos) {
        std::cerr << "Error: invalid password" << std::endl;
        return 1;
    }
    signal(SIGINT, handleSignal);
    signal(SIGTERM, handleSignal);
    signal(SIGQUIT, handleSignal);
    signal(SIGPIPE, SIG_IGN);

    try {
        Server server(port, password);
        server.init();
        server.start();
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    std::cout << "Server stopped." << std::endl;
}
