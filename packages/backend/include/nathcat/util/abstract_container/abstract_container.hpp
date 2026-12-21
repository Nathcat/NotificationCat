/**
 * @file abstract_container.hpp
 */

#ifndef _NATHCAT_ABSTRACT_CONTAINER
#define _NATHCAT_ABSTRACT_CONTAINER

#include <cstddef>
#include <vector>
namespace nathcat {
namespace util {
/**
 * @brief An abstract container. Contains abstract objects which
 * provide key value pair mappings.
 *
 * @tparam ObjectType The type of the object to contain.
 * @tparam KeyType The type of the key object.
 * @tparam ValueType The type of value which the object contains.
 * @param t The object to contain
 */
template <class ObjectType, typename KeyType, typename ValueType>
class AbstractContainer {
public:
  virtual ValueType operator[](KeyType k) const = 0;

  virtual std::size_t size() const = 0;

  virtual bool contains(KeyType k) const = 0;

  inline bool contains(const std::vector<KeyType> &k) const {
    for (int i = 0; i < k.size(); i++) {
      if (!contains(k.at(i)))
        return false;
    }

    return true;
  }
};
} // namespace util
} // namespace nathcat

#endif
