#ifndef _NATHCAT_NOTIF_CHANNELS_DISCORD
#define _NATHCAT_NOTIF_CHANNELS_DISCORD

#include "../notif.hpp"
#include "nathcat/data/app.hpp"
#include <cstdint>
#include <ctime>
#include <httplib.h>
#include <string>
#include <thread>

#define DEFAULT_ICON_URL                                                       \
  "https://cdn.nathcat.net/cloud/116bc634-b69a-11ef-9adc-067048c6a237.png"

#define DISCORD_WEBHOOK_HOST "https://discord.com"

namespace nathcat {
namespace notifications {
namespace channels {

struct author {
  std::string name;
  std::string icon_url;
};

inline void to_json(nlohmann::json &j, const struct author &a) {
  j = {{"name", a.name}, {"icon_url", a.icon_url}};
}

struct footer {
  std::string text;
  std::string icon_url;
};

inline void to_json(nlohmann::json &j, const struct footer &f) {
  j = {{"text", f.text}, {"icon_url", f.icon_url}};
}

struct thumbnail {
  std::string url;
};

inline void to_json(nlohmann::json &j, const struct thumbnail &t) {
  j = {{"url", t.url}};
}

struct embeds {
  uint32_t color;
  std::string title;
  struct author author;
  std::string description;
  struct thumbnail thumbnail;
  struct footer footer;
};

inline void to_json(nlohmann::json &j, const struct embeds &e) {
  j = {{"color", e.color},         {"title", e.title},
       {"author", e.author},       {"description", e.description},
       {"thumbnail", e.thumbnail}, {"footer", e.footer}};
}

class DiscordNotification : public Notification {
public:
  std::string username;
  std::string avatar_url;
  std::vector<struct embeds> embeds;

  inline DiscordNotification(std::string username, std::string avatar_url,
                             std::vector<struct embeds> embeds) {
    this->username = username;
    this->avatar_url = avatar_url;
    this->embeds = embeds;
  }
};

inline void to_json(nlohmann::json &j, const DiscordNotification &n) {
  j = {{"username", n.username},
       {"avatar_url", n.avatar_url},
       {"embeds", n.embeds}};
}

inline std::string get_user_webhook(uint32_t user) { return ""; }

class Discord : public Channel<DiscordNotification> {
  const std::string name() const { return "discord"; }

  notification_app_pair<DiscordNotification> transform(struct data::app &app,
                                                       Notification &n) const {
    std::string copyright = "NotificationCat © Nathcat 2026 - ";
    time_t now = time(0);
    tm ltm{};
    localtime_r(&now, &ltm);
    int year = 1900 + ltm.tm_year;
    copyright = copyright.append(std::to_string(year));

    return {app,
            {app.name,
             DEFAULT_ICON_URL,
             {{14605786,
               n.title,
               {app.name, DEFAULT_ICON_URL},
               n.content,
               DEFAULT_ICON_URL,
               {copyright, DEFAULT_ICON_URL}}}}};
  }

  void deliver(notification_app_pair<DiscordNotification> &n) const {
    httplib::Client c(DISCORD_WEBHOOK_HOST);
    std::string path = get_user_webhook(n.notification.user);
    auto res =
        c.Post(path, nlohmann::json(n.notification).dump(), "application/json");

    std::cout << std::this_thread::get_id()
              << " : Discord notification delivery: " << res->status
              << std::endl;
  }
};
} // namespace channels
} // namespace notifications
} // namespace nathcat

#endif
