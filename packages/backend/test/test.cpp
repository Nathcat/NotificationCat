#include <httplib.h>
#include <nlohmann/json.hpp>

int main() {
  httplib::Client c("http://localhost:8080");
  c.set_default_headers(httplib::Headers{
      {"Authorization",
       "Basic "
       "10:e11b7b1d1c59a03a0cc53bea230705cdbf069fde28ae5cf5a78a8ba4c742d3fe"}});

  auto res = c.Post(
      "/api/push?channel=discord",
      nlohmann::json{{"user", 1},
                     {"title", "Hello discord!"},
                     {"content", "This is a basic test of NotificationCat's "
                                 "notification delivery pipeline!"}}
          .dump(),
      "application/json");

  std::cout << res->status << std::endl;
  std::cout << res->body << std::endl;
}
