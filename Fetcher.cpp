#include <SFML/Network.hpp>
#include "Fetcher.hpp"
#include <iostream>



std::string Fetcher::fetchPage(const std::string& host, const std::string& uri)
{
	sf::Http http;
	if (!http.setHost(host)) {
		return ""; 
	}

	sf::Http::Request request(uri, sf::Http::Request::Method::Get);
	request.setField("User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/131.0.0.0 Safari/537.36");
	request.setField("Accept", "text/html,application/xhtml+xml,application/xml;q=0.9,*/*;q=0.8");
	request.setField("Accept-Language", "ru-RU,ru;q=0.9");


	sf::Http::Response response = http.sendRequest(request);


	if (response.getStatus() == sf::Http::Response::Status::Ok)
	{
		return response.getBody();
	}

	return "";

}

bool Fetcher::sendTelegramMessage(const std::string& token, const std::string& chatId, const std::string& text) {
	sf::Http http;
	if (!http.setHost("https://api.telegram.org")) {
		return false;
	}

	sf::Http::Request request("/bot" + token + "/sendMessage", sf::Http::Request::Method::Post);
	request.setField("Content-Type", "application/x-www-form-urlencoded");
	request.setBody("chat_id=" + chatId + "&text=" + urlEncode(text));

	auto response = http.sendRequest(request);

	return response.getStatus() == sf::Http::Response::Status::Ok;
}

std::string Fetcher::urlEncode(const std::string& value)
{
	std::ostringstream escaped;
	escaped.fill('0');
	escaped << std::hex << std::uppercase;

	for (unsigned char c : value)
	{
		if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~')
		{
			escaped << c;
		}
		else
		{
			escaped << '%' << std::setw(2) << static_cast<int>(c);
		}
	}


	return escaped.str();
}