/**
 * @file notif.hpp
 * @brief Defines structures related to notifications themselves.
 */

#ifndef _NOTIF
#define _NOTIF

#include "nathcat/data/app.hpp"
#include "nathcat/notif/exceptions.hpp"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <mutex>
#include <nlohmann/json.hpp>
#include <queue>
#include <string>
#include <thread>

namespace nathcat {
namespace notifications {

/**
 * @class notification
 * @brief General form of a notification
 *
 */
class Notification {
public:
  uint32_t user;
  std::string title;
  std::string content;

  inline Notification(uint32_t user, std::string title, std::string content) {
    this->user = user;
    this->title = title;
    this->content = content;
  }

  inline Notification() {}
};

inline void from_json(const nlohmann::json &j, Notification &n) {
  exceptions::MissingField::throw_if_missing(j, {"user", "title", "content"});

  j.at("user").get_to(n.user);
  j.at("title").get_to(n.title);
  j.at("content").get_to(n.content);
}

/**
 * @class IChannel
 * @brief Base channel class.
 *
 */
class IChannel {
public:
  virtual ~IChannel() = default;

  /**
   * @brief Get the name of this channel as it should appear in requests pushing
   * to this channel
   */
  const virtual std::string name() const = 0;

  /**
   * @brief Push a new notification into the channel for delivery
   *
   * @param app The DataCat app the notification is attached to
   * @param n The notification to deliver
   */
  virtual void push(struct data::app app, Notification n) = 0;

  /**
   * @brief Start the channel. This will spin up a number of threads which
   * pull from the channel's internal queue to deliver notifications
   *
   * @param threadCount The number of delivery threads to start.
   */
  virtual void start(int threadCount) = 0;

  /**
   * @brief Start the channel. Equivalent to start(1).
   */
  virtual void start() = 0;

  /**
   * @brief Stop all executing delivery threads
   */
  virtual void stop() = 0;
};

template <class T> struct notification_app_pair {
  struct data::app app;
  T notification;
};

/**
 * @brief Generic notification channel specification. Contains internal
 * threading, i.e. chanels are able to execute a number of threads to deliver
 * their own notifications
 *
 * @tparam T The specific notification type for this channel, must inherit
 * from nathcat::notifications::Notification
 */
template <class T> class Channel : public IChannel {
  static_assert(
      std::is_base_of<Notification, T>::value,
      "Channel type must inherit from nathcat::notifications::Notification");

private:
  std::queue<notification_app_pair<T>> queue;
  std::mutex queueMutex;

  std::vector<std::thread> threads;
  bool running = false;

  /**
   * @brief Notification delivery loop
   */
  void run() {
    std::cout << name() << " #" << std::this_thread::get_id()
              << ": channel started." << std::endl;

    while (running) {
      queueMutex.lock();
      if (queue.size() != 0) {
        notification_app_pair<T> n = queue.front();
        queue.pop();
        queueMutex.unlock();
        deliver(n);
      } else {
        queueMutex.unlock();
      }
    }
  }

public:
  /**
   * @brief Transforms a generic notification type into the specific type
   * expected by this channel
   *
   * @param n The notification to transform
   * @return The specific notification
   */
  virtual notification_app_pair<T> transform(struct data::app &app,
                                             Notification &n) const = 0;

  /**
   * @brief Deliver a notification
   *
   * @param n The notification to deliver
   */
  virtual void deliver(notification_app_pair<T> &n) const = 0;

  /**
   * @brief Get the name of this channel as it should appear in requests
   * pushing to this channel
   */
  const virtual std::string name() const = 0;

  inline void push(struct data::app app, Notification n) {
    queueMutex.lock();
    queue.push(transform(app, n));
    queueMutex.unlock();
  }

  inline void start(int threadCount) {
    assert(threads.size() == 0 && running == false);
    running = true;

    for (int i = 0; i < threadCount; i++) {
      threads.push_back(std::thread([this]() { this->run(); }));
    }
  }

  inline void start() { start(1); }

  inline void stop() {
    assert(threads.size() != 1 && running == true);
    running = false;

    for (int i = 0; i < threads.size(); i++) {
      threads.back().join();
      threads.pop_back();
    }

    assert(threads.size() == 0);
  }
};

} // namespace notifications
} // namespace nathcat

#endif
