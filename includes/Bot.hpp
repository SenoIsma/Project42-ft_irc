#ifndef BOT_HPP
#define BOT_HPP

#include "Client.hpp"
#include "Channel.hpp"
#include <vector>
#include <string>
#include <map>

class Bot {
public:
    Bot();

    void handleMessage(Client& sender, const std::string& msg, Channel* chan);

    std::string getHelpMessage() const;
    std::string getRules() const;

private:
    std::vector<std::string> _forbiddenWords;

    bool containsForbiddenWord(const std::string& msg) const;
};

#endif