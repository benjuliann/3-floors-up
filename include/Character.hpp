#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>

class Character {
 public:
  Character(const std::string& name, const std::string& description);
  virtual ~Character() = 0;

  std::string getName() const;
  std::string getDescription() const;

 private:
  std::string name;
  std::string description;
};

#endif