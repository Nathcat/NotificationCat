#ifndef _NATHCAT_DATA_APP
#define _NATHCAT_DATA_APP

#include <cstdint>
#include <nlohmann/json.hpp>
#include <string>

namespace nathcat {
namespace data {
struct app {
  uint32_t id;
  std::string name;
  uint32_t owner;
  std::string apiKey;
};

inline void from_json(const nlohmann::json &json, struct app &app) {
  json.at("id").get_to(app.id);
  json.at("name").get_to(app.name);
  json.at("owner").get_to(app.owner);
  json.at("apiKey").get_to(app.apiKey);
}
} // namespace data
} // namespace nathcat

#endif
