#pragma once

#include "widgets/stackedWidgets/playlistManagement/create/createPlaylist.h"
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

#include <vector>
#include <string>


struct addResponseData {
  int statusCode;
  std::string message;
};
addResponseData addSongsToPlaylist(std::vector<playlistEntry>, std::string playlistName);