#pragma once

#include <iostream>
#include <string>
#include <sys/socket.h>

class Client {
    private:
        int fd;
        std::string username;
        std::string nickname;
        std::string realname;
        std::string hostname;
        std::string inbuf;
        std::string outbuf;
        bool passOk;
        bool registered;
        bool dead;

    public:
        Client(int fd);

        std::string getUsername();
        std::string getNickname();
        std::string getRealname();
        std::string getHostname();
        int getFd();

        void setUsername(std::string username);
        void setNickname(std::string nickname);
        void setRealname(std::string realname);
        void setHostname(std::string hostname);
        void setFd(int fd);

        std::string getPrefix();

        bool corrPass();
        void setPass(bool v);

        bool isRegistered();
        void setRegistered(bool v);

        bool isDead();
        void setDead(bool v);

        std::string &getInbuf();
        std::string &getOutbuf();

        void appendToOutbuf(std::string msg);
};