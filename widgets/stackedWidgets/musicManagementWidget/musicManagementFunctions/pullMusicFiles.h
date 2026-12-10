#pragma once

#include <map>
#include <vector>
#include <string>
#include <unordered_map>
#include <variant>

struct song;
class pullMusicFiles {
  public:
    std::vector<song> findSongs();
    std::vector<song> songVector;
  private:
    static int callBack(void* data, int argc, char** argv, char** columnNames);
};

using SongKeyPointer = std::variant<const int*, const std::string*>;
struct song {
  int id;
  std::string songName;
  std::string artistName;
  std::string albumName;
  std::string fileLocation;

  std::unordered_map<std::string, SongKeyPointer> getKeyMap() const {
    return {
      {"id", &id},
      {"songName", &songName},
      {"artistName", &artistName},
      {"albumName", &albumName},
      {"fileLocation", &fileLocation}
    };
  };
};