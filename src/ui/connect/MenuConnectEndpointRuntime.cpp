#include "MenuConnect.hpp"

#include <string>
#include <string.h>
#include <stdlib.h>

namespace th105 {

// "host:port"; the port defaults to 10800.
void CMenuConnect::parse_endpoint(const std::string &endpoint)
{
    char destination[1024];
    char delimiter[4];
    char *context;

    strncpy_s(destination, sizeof(destination), endpoint.c_str(), 1023);
    strcpy(delimiter, ":");

    char *token = strtok_s(destination, delimiter, &context);
    if (token) {
        host.assign(token, strlen(token));
        if (context && strlen(context)) {
            char *port_text = strtok_s(0, delimiter, &context);
            port = atol(port_text);
            return;
        }
    } else {
        host.assign("");
    }

    port = 10800;
}


} // namespace th105
