#include "Bot.hpp"
#include <algorithm>
#include <sstream>
#include <iostream>

/*
    .   -'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-',-'   .
    |                              Constructor                                |
    '   -'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-',-'   '
*/

Bot::Bot() {
    _forbiddenWords.push_back("merde");
    _forbiddenWords.push_back("abruti");
    _forbiddenWords.push_back("minishell");
}

/*
    .   -'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-',-'   .
    |                              Public Methods                              |
    '   -'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-',-'   '
*/

void Bot::handleMessage(Client& sender, const std::string& msg, Channel* chan) {
    if (containsForbiddenWord(msg)) {
        std::string kick_msg = ":Bot KICK " + chan->getName() + " " + sender.getNickname() + " :Mot interdit détecté\r\n";
        chan->broadcast(kick_msg, &sender);
        chan->removeMember(&sender);
        sender.leaveChannel(chan->getName());
        std::cout << "[BOT] " << sender.getNickname() << " kické pour langage inapproprié" << std::endl;
    }
}

std::string Bot::getHelpMessage() const {
    return ":Bot :Liste des commandes : /JOIN /PART /PRIVMSG /QUIT /HELP /RULES\r\n";
}

std::string Bot::getRules() const {
    return ":Bot :La seule regle, ne pas insulter.\r\n";
}

/*
    .   -'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-',-'   .
    |                              Private Methods                              |
    '   -'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-'-,-',-'   '
*/

bool Bot::containsForbiddenWord(const std::string& msg) const {
    for (std::vector<std::string>::const_iterator it = _forbiddenWords.begin(); it != _forbiddenWords.end(); ++it) {
        if (msg.find(*it) != std::string::npos)
            return true;
    }
    return false;
}