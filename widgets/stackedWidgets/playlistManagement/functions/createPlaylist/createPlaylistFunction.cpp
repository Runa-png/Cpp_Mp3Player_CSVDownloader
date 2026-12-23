
#include "widgets/stackedWidgets/playlistManagement/functions/createPlaylist/createPlaylistFunction.h"
#include "cppFunctions/checkFileExists/checkFileExists.h"
#include "cppFunctions/sqlite3Wrapper/sqlite3wrapper.h"

#include <vector>
#include <string>
#include <iostream>

using namespace std;

addResponseData addSongsToPlaylist(vector<playlistEntry> playlistVector, string playlistName) {
  sqlite3wrapper sqlite3WrapperObject = sqlite3wrapper("appData/database.db");
  
  // Some users might try an empty playlist, don't let them do that
  if (!(playlistName.size() > 0)) {
    return {1, "Playlist Name Not Provided"};
  }

  // Some users might try an empty playlist
  if (!(playlistVector.size() > 0)) {
    return {2, "Playlist is empty"};
  }
  
  // Check the playlist name isn't already in use
  sqlite3WrapperObject.execute("SELECT id FROM playlistIDs WHERE playlistName = ?", playlistName);
  if (sqlite3WrapperObject.vectorMap.size() > 0) {
    return {3, "Playlist name already in use"};
  }

  // Create the insert into PlaylistIDs
  sqlite3WrapperObject.execute("INSERT INTO playlistIDs (playlistName, albumImage) VALUES (?,?)", playlistName, playlistVector.at(0).songData.fileLocation);
  
  
  // Get the playlist an ID that can be used in place of its name
  sqlite3WrapperObject.execute("SELECT id FROM playlistIDs WHERE playlistName = ?", playlistName);
  int id = -1;
  for (map<string, string> mapObj : sqlite3WrapperObject.vectorMap) {
    id = stoi(mapObj.at("id"));
  }

  // An ID was failed to assign in the playlistIDs table
  if (id < 0) {
    return {4, "Was not able to provide your playlist an ID"};
  }
  
  // Add each song to playlists
  for (playlistEntry playlistEntryObj : playlistVector) {
    song& songClass = playlistEntryObj.songData;
    sqlite3WrapperObject.execute("INSERT INTO playlists (playlist, fileLocation) VALUES (?,?)", to_string(id), songClass.fileLocation);
  }

  return {0, "Success!"};
}
