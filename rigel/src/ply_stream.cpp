#include "rigel/ply/ply_stream.hpp"

#include <fstream>

#include "rigel/exception.hpp"

namespace rigel::ply {

PlyStream::PlyStream(const Topology topology) : topology_(topology) {}

void PlyStream::Save(const std::filesystem::path &path) const {
  try {
    std::ofstream stream(path);

    stream.exceptions(std::ofstream::badbit | std::ofstream::eofbit | std::ofstream::failbit);

    stream << "ply"
           << "\nformat ascii 1.0"
           << "\nelement vertex " << positions_.size() << "\nproperty float x"
           << "\nproperty float y"
           << "\nproperty float z";

    if (Topology::TRIANGLE == topology_) {
      stream << "\nelement face " << indices_.size() / 3;
      stream << "\nproperty list uchar uint vertex_indices";
    } else if (Topology::LINE == topology_) {
      stream << "\nelement edge " << indices_.size() / 2 << "\nproperty uint vertex1"
             << "\nproperty uint vertex2";
    }

    stream << "\nend_header";

    for (const auto &position : positions_) {
      stream << '\n' << position;
    }

    if (Topology::TRIANGLE == topology_) {
      for (std::size_t i = 0; i < indices_.size(); i += 3) {
        stream << "\n3 " << indices_[i] << ' ' << indices_[i + 1] << ' ' << indices_[i + 3];
      }
    } else if (Topology::LINE == topology_) {
      for (std::size_t i = 0; i < indices_.size(); i += 2) {
        stream << "\n " << indices_[i] << ' ' << indices_[i + 1];
      }
    }
  } catch (const std::ofstream::failure &failure) {
    throw Exception("Failed to write: " + path.generic_string() + " :" + failure.what());
  }
}

PlyStream &PlyStream::operator<<(const math::vec3f &vec) {
  positions_.push_back(vec);

  return *this;
}

PlyStream &PlyStream::operator<<(const std::uint32_t index) {
  indices_.push_back(index);

  return *this;
}

} // namespace rigel::ply
