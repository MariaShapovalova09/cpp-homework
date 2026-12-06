//метод swapped() возвращает новую пару Pair<T2, T1> с переставленными полями
//Команда swap room i / swap course i печатает пару с индексом i в перевёрнутом виде
//concept Printable<T> значение типа T можно вывести в ostream через <<
// оба параметра Pair должны быть Printable
// concept EqualComparable<T> для T есть ==, результат приводится к bool
// подключён к operator== через requires
// Pair<std::vector<int>, int> не скомпилируется, так как vector нельзя вывести через <<
#include <concepts>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

template <typename T>
concept Printable = requires(std::ostream& out, const T& x) {
  { out << x } -> std::convertible_to<std::ostream&>;
};

template <typename T>
concept EqualComparable = requires(const T& a, const T& b) {
  { a == b } -> std::convertible_to<bool>;
};

template <Printable T1, Printable T2>
class Pair {
public:
  T1 first;
  T2 second;

  Pair(const T1& f, const T2& s) : first(f), second(s) {}

  bool operator==(const Pair& other) const
    requires EqualComparable<T1> && EqualComparable<T2>
  {
    return first == other.first && second == other.second;
  }

  Pair<T2, T1> swapped() const {
    return Pair<T2, T1>(second, first);
  }

  friend std::ostream& operator<<(std::ostream& out, const Pair& p) {
    return out << "(" << p.first << ", " << p.second << ")";
  }
};

bool noExtra(std::istringstream& in) {
  std::string extra;
  return !(in >> extra);
}

bool readIndex(std::istringstream& in, std::size_t size, std::size_t& index) {
  int i = 0;
  if (!(in >> i) || i < 0 || static_cast<std::size_t>(i) >= size) {
    return false;
  }
  index = static_cast<std::size_t>(i);
  return true;
}

template <typename A, typename B>

bool run(std::vector<Pair<A, B>>& log, const std::string& command, std::istringstream& in) {
  if (command == "put") {
    A a;
    B b;
    if (!(in >> a >> b) || !noExtra(in)) {
      return false;
    }
    log.push_back(Pair<A, B>(a, b));
  } else if (command == "print") {
    if (!noExtra(in)) {
      return false;
    }
    if (log.empty()) {
      std::cout << "(empty)\n";
      return true;
    }
    for (std::size_t i = 0; i < log.size(); ++i) {
      if (i > 0) std::cout << ' ';
      std::cout << log[i];
    }
    std::cout << '\n';
  } else if (command == "find") {
    A key;
    if (!(in >> key) || !noExtra(in)) {
      return false;
    }
    for (const Pair<A, B>& p : log) {
      if (p.first == key) {
        std::cout << p << '\n';
        return true;
      }
    }
    return false;
  } else if (command == "eq") {
    std::size_t i = 0;
    std::size_t j = 0;
    if (!readIndex(in, log.size(), i) || !readIndex(in, log.size(), j) || !noExtra(in)) {
      return false;
    }
    if (log[i] == log[j]) {
      std::cout << "equal\n";
    } else {
      std::cout << "not equal\n";
    }
  } else if (command == "swap") {
    std::size_t i = 0;
    if (!readIndex(in, log.size(), i) || !noExtra(in)) {
      return false;
    }
    std::cout << log[i].swapped() << '\n';
  } else {
    return false;
  }
  return true;
}

int main() {
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;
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

    std::string name;
    in >> name;
    bool ok = false;
    if (name == "room") {
      ok = run(room, command, in);
    } else if (name == "course") {
      ok = run(course, command, in);
    }

    if (!ok) {
      std::cout << "error\n";
    }
  }

  return 0;
}
