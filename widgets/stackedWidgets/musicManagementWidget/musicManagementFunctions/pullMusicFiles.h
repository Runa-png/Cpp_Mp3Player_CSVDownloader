#pragma once

#include <map>
#include <vector>
#include <string>

struct song;
class pullMusicFiles {
  public:
    std::vector<song> findSongs();
    std::vector<song> songVector;
  private:
    static int callBack(void* data, int argc, char** argv, char** columnNames);
};

struct song {
  int id;
  std::map<std::string, std::string> songDataVector;
};