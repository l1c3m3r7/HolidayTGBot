#pragma once

#include <string>
#include <sstream>
#include <iomanip>

class Fetcher {
public: 
	std::string fetchPage(const std::string& host, const std::string& uri);
	bool sendTelegramMessage(const std::string& token, const std::string& chatId, const std::string& text);

private: 
	std::string urlEncode(const std::string& value);
};