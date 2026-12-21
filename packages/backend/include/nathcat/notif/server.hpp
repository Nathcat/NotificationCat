#ifndef _NOTIF_SERVER
#define _NOTIF_SERVER

#include "nathcat/notif/notif.hpp"
#include <vector>
namespace nathcat {
namespace notifications {
namespace server {
extern std::vector<std::unique_ptr<IChannel>> channels;
} // namespace server
} // namespace notifications
} // namespace nathcat

#endif
