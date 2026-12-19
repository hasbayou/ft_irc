#pragma once

#include "client.hpp"
#include <iostream>
#include <vector>
#include <set>
#include <sstream>

class Channel {
    private:
        std::string name;
        std::string topic;
        std::string key;
        size_t limit;
        bool inviteOnly;
        bool topicRestricted;
        std::vector<Client *> members;
        std::vector<Client *> operators;
        std::vector<Client *> invited;

    public:
        Channel(std::string name) : name(name), limit(0), inviteOnly(false), topicRestricted(false) {}

        std::string &getName() { return name; }
        std::string &getTopic() { return topic; }
        std::string &getPassword() { return key; }
        size_t getLimit() { return limit; }
        bool isInviteOnly() { return inviteOnly; }
        bool isTopicRestricted() { return topicRestricted; }
        bool hasKey() { return !key.empty(); }
        size_t size() { return members.size(); }
        std::vector<Client *> &getMembers() { return members; }
        
        void setTopic(std::string &t) { topic = t; }
        void setPassword(const std::string &k) { key = k; }
        void setLimit(size_t l) { limit = l; }
        void setInviteOnly(bool v) { inviteOnly = v;}
        void setTopicRestricted(bool v) { topicRestricted = v; }

        bool hasMember(Client *c);
        bool isOperator(Client *c);
        bool isInvited(Client *c);

        void addMember(Client *c);
        void removeMember(Client *c);
        void addOperator(Client *c);
        void removeOperator(Client *c);
        void invite(Client *c);
        void uninvite(Client *c);

        void broadcast(const std::string &msg, Client *except = NULL);
        std::string getModeString(bool showParams);
        std::string namesList();
};