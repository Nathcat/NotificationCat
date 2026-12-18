#ifndef _NOTIF_EXCEPTIONS
#define _NOTIF_EXCEPTIONS

#include <exception>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

namespace nathcat {
namespace notifications {
namespace exceptions {
class MissingField : public std::exception {
public:
  std::string msg;

  inline MissingField(std::string name) {
    msg = std::string("Missing field '").append(name).append("'.");
  }

  const char *what() const noexcept { return msg.data(); }

  /**
   * @brief Throw if the provided JSON object is missing any of the provided
   * fields
   *
   * @param j The JSON object to search
   * @param names The names to assert on the JSON object
   */
  inline static void throw_if_missing(const nlohmann::json &j,
                                      const std::vector<std::string> names) {
    for (int i = 0; i < names.size(); i++) {
      if (!j.contains(names.at(i)))
        throw MissingField(names.at(i));
    }
  }
};
} // namespace exceptions
} // namespace notifications
} // namespace nathcat

#endif
