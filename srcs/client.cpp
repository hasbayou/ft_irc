#include "../includes/client.hpp"

Client::Client(int fd) : fd(fd), passOk(false), registered(false), dead(false) {}

std::string Client::getUsername() { return username; }
std::string Client::getNickname() { return nickname; }
std::string Client::getRealname() { return realname; }
std::string Client::getHostname() { return hostname; }
int Client::getFd() { return fd; }

void Client::setUsername(std::string username) { this->username = username; }
void Client::setNickname(std::string nickname) { this->nickname = nickname; }
void Client::setRealname(std::string realname) { this->realname = realname; }
void Client::setHostname(std::string hostname) { this->hostname = hostname; }
void Client::setFd(int fd) { this->fd = fd; }

std::string Client::getPrefix() {
    return (nickname.empty() ? "*" :  nickname) + "!" + (username.empty() ? "*" : username + "@" +  hostname);
}

bool Client::corrPass() { return passOk; }
void Client::setPass(bool v) { passOk = v; }
bool Client::isRegistered() { return registered; }
void Client::setRegistered(bool v) { registered = v; }
bool Client::isDead() { return dead; }
void Client::setDead(bool v) { dead = v; }

std::string &Client::getInbuf() { return inbuf; }
std::string &Client::getOutbuf() { return outbuf; }

void Client::appendToOutbuf(std::string msg) {
    if (!dead)
        outbuf += msg;
}