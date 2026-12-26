#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>

namespace poddubnyj {
  const int OK = 0;
  const int FAIL = 1;
  const std::size_t INITIAL_CAPACITY = 16;

  int readLine(std::istream &in, char *&source, std::size_t &length);
  char *removeLatin(char *dest, const char *source) noexcept;
  char *mixStrings(char *dest, const char *first, const char *second) noexcept;
}

int poddubnyj::readLine(std::istream &in, char *&source, std::size_t &length)
{
  std::size_t capacity = INITIAL_CAPACITY;
  source = static_cast< char * >(std::malloc(capacity));
  if (source == nullptr) {
    return FAIL;
  }

  length = 0;
  char symbol = 0;
  while (in.get(symbol) && symbol != '\n') {
    if (length + 1 >= capacity) {
      if (capacity > std::numeric_limits< std::size_t >::max() / 2) {
        std::free(source);
        source = nullptr;
        return FAIL;
      }

      const std::size_t new_capacity = capacity * 2;
      char *const grown = static_cast< char * >(std::malloc(new_capacity));
      if (grown == nullptr) {
        std::free(source);
        source = nullptr;
        return FAIL;
      }

      std::memcpy(grown, source, length);
      std::free(source);
      source = grown;
      capacity = new_capacity;
    }

    source[length++] = symbol;
  }

  if (in.bad() || (length == 0 && in.eof())) {
    std::free(source);
    source = nullptr;
    return FAIL;
  }

  source[length] = '\0';
  return OK;
}

char *poddubnyj::removeLatin(char *dest, const char *source) noexcept
{
  std::size_t out_index = 0;
  for (std::size_t i = 0; source[i] != '\0'; ++i) {
    if (!std::isalpha(static_cast< unsigned char >(source[i]))) {
      dest[out_index++] = source[i];
    }
  }

  dest[out_index] = '\0';
  return dest;
}

char *poddubnyj::mixStrings(char *dest, const char *first, const char *second) noexcept
{
  const std::size_t first_len = std::strlen(first);
  const std::size_t second_len = std::strlen(second);
  const std::size_t max_len = (first_len > second_len) ? first_len : second_len;

  std::size_t out_index = 0;
  for (std::size_t i = 0; i < max_len; ++i) {
    if (i < first_len) {
      dest[out_index++] = first[i];
    }

    if (i < second_len) {
      dest[out_index++] = second[i];
    }
  }

  dest[out_index] = '\0';
  return dest;
}

int main()
{
  char *source = nullptr;
  std::size_t length = 0;
  if (poddubnyj::readLine(std::cin, source, length) != poddubnyj::OK) {
    std::cerr << "error: input or memory error\n";
    return poddubnyj::FAIL;
  }

  const char second[] = "def_";
  if (length > std::numeric_limits< std::size_t >::max() - sizeof(second)) {
    std::free(source);
    std::cerr << "error: string too long\n";
    return poddubnyj::FAIL;
  }

  const std::size_t mixed_size = length + sizeof(second);
  char *const mixed = static_cast< char * >(std::malloc(mixed_size));
  if (mixed == nullptr) {
    std::free(source);
    std::cerr << "error: memory allocation failed\n";
    return poddubnyj::FAIL;
  }

  poddubnyj::mixStrings(mixed, source, second);
  poddubnyj::removeLatin(source, source);

  std::cout << source << '\n';
  std::cout << mixed << '\n';

  std::free(mixed);
  std::free(source);
  return poddubnyj::OK;
}
