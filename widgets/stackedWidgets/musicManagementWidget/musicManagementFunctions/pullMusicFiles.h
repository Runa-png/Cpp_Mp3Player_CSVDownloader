#include <map>
#include <vector>
#include <string>

class pullMusicFiles {
  public:
    std::vector<std::map<std::string, std::string>> findSongs();
    std::vector<std::map<std::string, std::string>> songDataVector;
  private:
    static int callBack(void* data, int argc, char** argv, char** columnNames);
};