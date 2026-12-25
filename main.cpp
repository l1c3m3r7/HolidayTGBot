#include "BotFacade.hpp"
#include <chrono>
#include <thread>

int main()
{
    std::this_thread::sleep_for(std::chrono::seconds(15));

    HolidayBot bot;
    bot.sendDailyReport();

    return 0;
}
