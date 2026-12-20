#pragma once

#include <exception>
#include <string>

namespace webgpu {

class Exception : public std::exception {
public:
  explicit Exception(std::string message);

  [[nodiscard]] const char *what() const override;

private:
  std::string message_;
};

} // namespace webgpu
