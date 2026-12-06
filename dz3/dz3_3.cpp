// Copy-and-swap: operator=(const Draft&) - создаётся временная копия tmp,
// затем swap(tmp), старый буфер освобождает деструктор tmp
// Move-and-swap: operator=(Draft&&) - временный объект tmp создаётся перемещением
// из источника, затем swap(tmp). Источник после этого пуст (data_ == nullptr, size_ == 0)
// move a a: содержимое остаётся прежним. tmp забирает буфер у a, а swap сразу
// возвращает его обратно, поэтому текст не теряется и append a text работает дальше
// copy a a: tmp - копия a, после swap содержимое то же, старый буфер удаляет tmp

#include <algorithm>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>

class Draft {
  char* data_;
  std::size_t size_;
  std::size_t capacity_;

public:
  Draft() : data_(nullptr), size_(0), capacity_(0) {}

  ~Draft() {
    delete[] data_;
  }

  Draft(const Draft& other) : data_(nullptr), size_(other.size_), capacity_(other.size_) {
    if (size_ > 0) {
      data_ = new char[size_];
      std::memcpy(data_, other.data_, size_);
    }
  }

  Draft(Draft&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  Draft& operator=(const Draft& other) {
    Draft tmp(other);
    swap(tmp);
    return *this;
  }

  Draft& operator=(Draft&& other) noexcept {
    Draft tmp(std::move(other));
    swap(tmp);
    return *this;
  }

  void swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void append(const char* s) {
    std::size_t len = std::strlen(s);
    if (len == 0) {
      return;
    }
    if (size_ + len > capacity_) {
      std::size_t newCapacity = std::max(capacity_ * 2, size_ + len);
      char* newData = new char[newCapacity];
      if (size_ > 0) {
        std::memcpy(newData, data_, size_);
      }
      delete[] data_;
      data_ = newData;
      capacity_ = newCapacity;
    }
    std::memcpy(data_ + size_, s, len);
    size_ += len;
  }

  void append(const std::string& s) {
    append(s.c_str());
  }

  void clear() {
    size_ = 0;
  }

  friend std::ostream& operator<<(std::ostream& out, const Draft& d) {
    if (d.size_ == 0) {
      return out << "(empty)";
    }
    return out.write(d.data_, d.size_);
  }
};

int main() {
  std::map<std::string, Draft> drafts;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    std::string command;
    if (!(in >> command)) {
      continue;
    }
    if (command == "quit") {
      break;
    }

    std::string first;
    std::string second;
    std::string extra;
    in >> first >> second;
    bool hasExtra = static_cast<bool>(in >> extra);

    if (command == "new" && !first.empty() && second.empty()) {
      drafts[first] = Draft();
    } else if (command == "append" && drafts.count(first) && !second.empty() && !hasExtra) {
      drafts[first].append(second);
    } else if (command == "copy" && drafts.count(first) && drafts.count(second) && !hasExtra) {
      drafts[first] = drafts[second];
    } else if (command == "move" && drafts.count(first) && drafts.count(second) && !hasExtra) {
      drafts[first] = std::move(drafts[second]);
    } else if (command == "show" && drafts.count(first) && second.empty()) {
      std::cout << drafts[first] << '\n';
    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}