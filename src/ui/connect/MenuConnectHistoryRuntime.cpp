#include "MenuConnectStateRuntime.hpp"

#include <deque>
#include <string>

namespace th105 {

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer, const char *format, ...);
extern "C" const char connect_endpoint_port_format[];

// Moves "host:port" to the front of the connection history, which keeps
// the last five.
void CMenuConnect::remember_endpoint()
{
    char source[260];
    wsprintfA(source, connect_endpoint_port_format, host.c_str(), port);

    std::string key(source);
    for (std::deque<std::string>::iterator it =
             config->connect_history.begin();
         it != config->connect_history.end();
         ++it) {
        if (*it == key) {
            config->connect_history.erase(it);
            break;
        }
    }

    config->connect_history.push_front(std::string(source));
    if (config->connect_history.size() > 5)
        config->connect_history.pop_back();
}

} // namespace th105
