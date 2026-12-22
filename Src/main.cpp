#include"main.hpp"

int main(){
std::vector<std::string> test;
std::string word;

while (std::getline(std::cin, word) && !word.empty()) {
    test.push_back(word);
}

return 0;

}
