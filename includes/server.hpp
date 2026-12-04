
#pragma once

#include <csignal>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
#include "client.hpp"
#include "channels.hpp"
#include <unistd.h>

extern volatile sig_atomic_t g_running;

std::string strToLower(const std::string &s);
std::string strToUpper(const std::string &s);
std::vector<std::string> splitComma(const std::string &s);

class Server {
    private:
        int port;
        std::string password;
        int srvSocket;

        std::map<int, Client *> clients;
        std::map<std::string, Channel *> channels;

        Server(const Server &);
        Server &operator=(const Server &);

        void acceptClients();
        void handleRead(Client *c);
        void handleLine(Client *c, std::string &line);
        void flush(Client *c);
        void reapDead();

    public:
        Server(int port, const std::string &password);
        ~Server();

        void init();
        void start();

        const std::string &getPassword() const;

        Client *getClientByNick(const std::string &nick);
        Channel *getChannel(const std::string &name);
        Channel *createChannel(const std::string &name);
        void removeChannelIfEmpty(Channel *ch);

        std::vector<Client *> getPeers(Client *c);
        void disconnect(Client *c, const std::string &reason);
};
