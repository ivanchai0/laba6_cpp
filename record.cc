#include "record.h"

namespace lab6 {

Record::Record(int id, const std::string& name) : id_(id), name_(name) {}

bool Record::operator==(const Record& other) const { return id_ == other.id_; }

bool Record::operator<(const Record& other) const { return id_ < other.id_; }

std::ostream& operator<<(std::ostream& out, const Record& record) {
  return out << '[' << record.id_ << ", " << record.name_ << ']';
}

}  // namespace lab6
