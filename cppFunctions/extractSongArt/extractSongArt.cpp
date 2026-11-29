#include <QPixmap>

#include <string>

#include "cppFunctions/extractSongArt/extractSongArt.h"

#include <taglib/mpegfile.h>
#include <taglib/id3v2tag.h>
#include <taglib/attachedpictureframe.h>

QPixmap extractArt(std::string location) {
  TagLib::MPEG::File file(location.c_str()); // c_str converts std::string to char*, just in case you forget

  auto* tags = file.ID3v2Tag();

  auto* frame = dynamic_cast<TagLib::ID3v2::AttachedPictureFrame*>(
    tags->frameList("APIC").front()
  );

  auto imageData = frame->picture();

  QPixmap pixmap;
  pixmap.loadFromData(
    reinterpret_cast<const uchar*>(imageData.data()),
    imageData.size()
  );

  return pixmap;
}