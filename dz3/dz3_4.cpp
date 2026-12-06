// моя команда: filter_min k - оставить заявки с priority >= k (лямбда с захватом k)
// функтор IsCourse - filter_course, лямбда - sort_priority, std::function - keepIf

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
};

std::ostream& operator<<(std::ostream& out, const Request& r) {
  return out << r.id << ':' << r.course << ':' << r.priority;
}

class IsCourse {
  int course_;

public:
  IsCourse(int course) : course_(course) {}

  bool operator()(const Request& r) {
    return r.course == course_;
  }
};

void keepIf(std::vector<Request>& requests, std::function<bool(const Request&)> pred) {
  std::vector<Request> result;
  for (const Request& r : requests) {
    if (pred(r)) {
      result.push_back(r);
    }
  }
  requests = result;
}

void printAll(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  for (std::size_t i = 0; i < requests.size(); ++i) {
    if (i > 0) std::cout << ' ';
    std::cout << requests[i];
  }
  std::cout << '\n';
}

int main() {
  std::vector<Request> requests;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    std::string command;
    in >> command;

    if (command == "quit") {
      break;
    }

    if (command == "add") {
      Request r;
      if (in >> r.id >> r.course >> r.priority) {
        requests.push_back(r);
      } else {
        std::cout << "error\n";
      }
    } else if (command == "print") {
      printAll(requests);
    } else if (command == "filter_course") {
      int c;
      if (in >> c) {
        keepIf(requests, IsCourse(c));
      } else {
        std::cout << "error\n";
      }
    } else if (command == "sort_priority") {
      std::sort(requests.begin(), requests.end(),
        [](const Request& a, const Request& b) { return a.priority > b.priority; });
    } else if (command == "filter_min") {
      int k;
      if (in >> k) {
        keepIf(requests, [k](const Request& r) { return r.priority >= k; });
      } else {
        std::cout << "error\n";
      }
    } else {
      std::cout << "error\n";
    }
  }

  return 0;
}
