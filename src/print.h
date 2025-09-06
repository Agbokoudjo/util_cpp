/*!
 * This file is part of the project by AGBOKOUDJO Franck.
 *
 * (c) AGBOKOUDJO Franck <internationaleswebservices@gmail.com>
 * Phone: +229 01 67 25 18 86
 * LinkedIn: https://www.linkedin.com/in/internationales-web-apps-services-120520193/
 * Github: https://github.com/Agbokoudjo/
 * Company: INTERNATIONALES WEB APPS & SERVICES
 *
 * For more information, please feel free to contact the author.
 */

#pragma once 
#include <sstream>

template<typename... Args>
std::string oss_printf(Args&&... args) {
    std::ostringstream oss;
    (oss << ... << args); // C++17 fold expression : injecte tous les args dans le flux
    return oss.str();
}
