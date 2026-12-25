#include "Parser.hpp"

std::vector<std::string> Parser::parseTodayHolidays(const std::string& html) {
	std::vector<std::string> holidays;
	
	size_t listStart = html.find("class=\"holidays-items\"");
	if (listStart == std::string::npos) 
	{
		return holidays;
	}

	size_t listEnd = html.find("<ul>", listStart); 
	if (listEnd == std::string::npos)
	{
		return holidays;
	}

	std::string listBlock = html.substr(listStart, listEnd - listStart);

	size_t pos = 0;
        while (true)
        {
            size_t liStart = listBlock.find("<li", pos);
            if (liStart == std::string::npos)
            {
                break;
            }

            size_t contentStart = listBlock.find('>', liStart);
            size_t liEnd = listBlock.find("</li>", contentStart);
            if (contentStart == std::string::npos || liEnd == std::string::npos)
            {
                break;
            }

            contentStart += 1; 
            std::string item = listBlock.substr(contentStart, liEnd - contentStart);

            size_t tagPos = item.find("<a");
            if (tagPos == std::string::npos)
            {
                tagPos = item.find("<span");
            }

            if (tagPos != std::string::npos)
            {
                size_t textStart = item.find('>', tagPos);
                if (textStart != std::string::npos)
                {
                    textStart += 1; 
                    size_t textEnd = item.find('<', textStart); 
                    if (textEnd != std::string::npos)
                    {
                        std::string title = item.substr(textStart, textEnd - textStart);
                        holidays.push_back(title);
                    }
                }
            }

            pos = liEnd + 5;
        }

    return holidays;
}
