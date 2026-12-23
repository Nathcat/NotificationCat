#include "nathcat/notif/channels/discord.hpp"
#include <nathcat/notif/server.hpp>

namespace nathcat {
namespace notifications {
namespace server {
std::vector<std::unique_ptr<IChannel>> channels{};
}
} // namespace notifications
} // namespace nathcat
