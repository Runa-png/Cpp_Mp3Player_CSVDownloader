#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

#include "widgets/stackedWidgets/playlistManagement/create/createPlaylist.h"

createPlaylist::createPlaylist() : QWidget() {
  QVBoxLayout* topLayout = new QVBoxLayout(this);

  topLayout->addWidget(new QLabel("Creating Playlist"));
}