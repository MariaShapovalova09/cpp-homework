// avg - напечатать средний балл по всем записям
#include <iostream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class LabError: public std::runtime_error {
  public:
    explicit LabError(const std::string& m) : std::runtime_error(m) {}
};

class ParseError: public LabError {
  public:
    explicit ParseError(const std::string& m) : LabError(m) {}
};

class RangeError: public LabError {
  public:
    explicit RangeError(const std::string& m) : LabError(m) {}
};

class StateError: public LabError {
  public:
    explicit StateError(const std::string& m) : LabError(m) {}
};

struct Record {
  int id;
  int score;
};

std::ostream& operator<< (std::ostream& out, const Record& r) {
  return out << r.id << ':' << r.score;
};

class Journal {
  std::vector<Record> records_;
public:
  void add(int id, int score) {
    if (score < 0 || score > 10) {
      throw RangeError("score out of range");
    }
    records_.push_back(Record{id, score});
  }
  
  void dontdo () {
    if (records_.empty()) {
      throw StateError("nothing to undo");
    }
    records_.pop_back();
  }

  void write(std::ostream& out) const {
    if (records_.empty()) {
      out << "(empty)\n";
      return;
    }
    for (std::size_t i = 0; i < records_.size(); ++i) {
      if (i > 0) out << ' ';
      out << records_[i];
    }
    out << '\n';
  }

  double average() const {
    if (records_.empty()) {
      throw StateError("no records");
    }
    int sum = 0;
    for (const Record& r : records_) {
      sum += r.score;
    }
    return static_cast<double>(sum) / records_.size();
  }
};

void expectEnd(std::istringstream& in) {
    std::string extra;
    if (in >> extra) {
        throw ParseError("too many arguments");
    }
}

void makeAdd(Journal& journal, std::istringstream& in) {
    int id = 0;
    int score = 0;
    if (!(in >> id >> score)) {
        throw ParseError("expected: add id score");
    }
    expectEnd(in);
    journal.add(id, score);
}

void makeUndo(Journal& journal, std::istringstream& in) {
    expectEnd(in);
    journal.dontdo();
}

void makeList(const Journal& journal, std::istringstream& in) {
    expectEnd(in);
    journal.write(std::cout);
}

void makeAvg(const Journal& journal, std::istringstream& in) {
    expectEnd(in);
    double avg = journal.average();
    std::cout << std::fixed << std::setprecision(1) << avg << '\n';
}

int main() {
    Journal journal;
    std::string line;

    while (std::getline(std::cin, line)) {
      std::istringstream in(line);
      std::string command;
      if (!(in >> command)) {
        continue;
      }
      if (command == "stop") {
        break;
      }
      try {
        if (command == "add") {
          makeAdd(journal, in);
        } else if (command == "undo") {
            makeUndo(journal, in);
        } else if (command == "list") {
            makeList(journal, in);
        } else if (command == "avg") {
            makeAvg(journal, in);
        } else {
            throw ParseError("unknown command");
        }
      } catch (const LabError& e) {
          std::cout << "error: " << e.what() << '\n';
      }
    }

  return 0;
}