#ifndef _NATHCAT_HTTPLIB_REQUEST_PARAM_CONTAINER
#define _NATHCAT_HTTPLIB_REQUEST_PARAM_CONTAINER

#include "nathcat/util/abstract_container/abstract_container.hpp"
#include <cstddef>
#include <httplib.h>
#include <string>
namespace nathcat {
namespace util {
class HttplibRequestParamContainer
    : public AbstractContainer<httplib::Request &, std::string, std::string> {
private:
  const httplib::Request &req;

public:
  inline HttplibRequestParamContainer(const httplib::Request &req) : req(req) {}

  inline std::string operator[](std::string k) const {
    return req.get_param_value(k);
  }

  inline std::size_t size() const { return req.params.size(); }

  using AbstractContainer::contains;

  inline bool contains(std::string k) const { return req.has_param(k); }
};
} // namespace util
} // namespace nathcat

#endif
