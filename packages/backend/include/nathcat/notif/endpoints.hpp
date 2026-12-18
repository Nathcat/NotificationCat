#ifndef _NOTIF_ENDPOINTS
#define _NOTIF_ENDPOINTS

#include <httplib.h>

namespace nathcat {
namespace notifications {
namespace endpoints {
void push_notification(const httplib::Request &req, httplib::Response &res);
}
} // namespace notifications
} // namespace nathcat

#endif
