#include "BotFacade.hpp"
#include <iostream>
#include <utility>
#include <vector>
#include <fstream>
#include <iostream>
#include <utility>

HolidayBot::HolidayBot(std::string configPath)
    : m_configPath(std::move(configPath))
{
}

bool HolidayBot::loadConfig()
{
    std::ifstream file(m_configPath);
    if (!file.is_open())
    {
        return false;
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        if (line.rfind("TOKEN=", 0) == 0)
        {
            m_token = line.substr(6);
        }
        else if (line.rfind("CHAT_ID=", 0) == 0)
        {
            m_chatId = line.substr(8);
        }
    }

    return !m_token.empty() && !m_chatId.empty();
}

void HolidayBot::sendDailyReport()
{
    if (!loadConfig())
    {
        std::cerr << "Ошибка: не удалось прочитать TOKEN и CHAT_ID из " << m_configPath << '\n';
        return;
    }

    std::string html = m_fetcher.fetchPage("https://my-calend.ru", "/holidays");
    if (html.empty())
    {
        std::cerr << "Не удалось скачать страницу с праздниками.\n";
        return;
    }

    std::vector<std::string> holidays = m_parser.parseTodayHolidays(html);
    if (holidays.empty())
    {
        std::cerr << "Не удалось распарсить список праздников.\n";
        return;
    }

    std::string message = "🎉 Праздники сегодня:\n\n";
    for (const auto& holiday : holidays)
    {
        message += "• " + holiday + "\n";
    }

    if (!m_fetcher.sendTelegramMessage(m_token, m_chatId, message))
    {
        std::cerr << "Ошибка при отправке сообщения в Telegram.\n";
    }
}
