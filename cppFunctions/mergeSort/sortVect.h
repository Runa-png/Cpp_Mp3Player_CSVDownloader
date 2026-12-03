#include <vector>
#include <map>
#include <string>

class song;
class sortVector {
  public:
    sortVector(std::vector<song>, std::string);
    std::vector<song> start();
    void split();
    std::vector<std::vector<song>> merge();

    // Variables
    std::string selectedKey;
    std::vector<song> const& allSongDataVector;
    std::vector<std::vector<song>> changeableSongDataVectorVector;
    std::vector<song> changeableSongDataVector; // DO NOT CONFUSE WITH VectorVector
};
