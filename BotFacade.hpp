#pragma once

#include "Fetcher.hpp"
#include "Parser.hpp"
#include <string>

class HolidayBot
{
public:
    explicit HolidayBot(std::string configPath = "config.txt");
    void sendDailyReport();

private:
    bool loadConfig();

    std::string m_configPath;
    std::string m_token;
    std::string m_chatId;
    Fetcher m_fetcher;
    Parser m_parser;
};
