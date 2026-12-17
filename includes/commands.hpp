#pragma once

#include <iostream>
#include "client.hpp"
#include "server.hpp"
#include "replies.hpp"
#include <algorithm>
#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <unistd.h>

class Server;

typedef std::vector<std::string> Args;

void sendTopic(Client *c, Channel *ch);
bool need(Client *c, const Args &a, size_t n, const char *cmd);
Channel *joinedChannel(Client *c, std::string &name, Server &srv);

class Cmd {
    public:
        //registration
        static void pass(Client *c, Args &a, Server &srv);
        static void nick(Client *c, Args &a, Server &srv);
        static void user(Client *c, Args &a);
        static void quit(Client *c, Args &a, Server &srv);
        static void ping(Client *c, Args &a);
         //channels && messages
        static void join(Client *c, Args &a, Server &srv);
        static void privmsg(Client *c, Args &a, Server &srv);
         //operator cmds
        static void kick(Client *c, Args &a, Server &srv);
        static void invite(Client *c, Args &a, Server &srv);
        static void topic(Client *c, Args &a, Server &srv);
        static void mode(Client *c, Args &a, Server &srv);
};