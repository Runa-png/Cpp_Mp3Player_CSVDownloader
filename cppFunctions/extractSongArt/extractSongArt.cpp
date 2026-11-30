#include <QPixmap>

#include <string>
#include <iostream>

#include "cppFunctions/extractSongArt/extractSongArt.h"

#include <taglib/mpegfile.h>
#include <taglib/id3v2tag.h>
#include <taglib/attachedpictureframe.h>

// Rounded edges
#include "colors/colors.h"
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QColor>
#include <QRectF>

QPixmap extractArt(std::string location, int radius) {
  TagLib::MPEG::File file(location.c_str()); // c_str converts std::string to char*, just in case you forget

  if (!file.isValid()) {
    std::cout << "MP3 file is invalid or couldn't be opened" << std::endl;
    return QPixmap();
  }
  
  if (!file.ID3v2Tag()) {
    std::cout << "No ID3v2 tags found" << std::endl;
    return QPixmap();
  }
  
  auto* tags = file.ID3v2Tag();
  if (!tags) {
    std::cout << "tags are nonexistant" << std::endl;
    return QPixmap();
  }

  auto* frame = dynamic_cast<TagLib::ID3v2::AttachedPictureFrame*>(
    tags->frameList("APIC").front()
  );

  if (!frame) {
    std::cout << "frame is nonexistant" << std::endl;
    return QPixmap();
  }

  auto imageData = frame->picture();

  if (imageData.isEmpty()) {
    std::cout << "imageData is empty" << std::endl;
    return QPixmap();
  }

  QPixmap pixmap;
  pixmap.loadFromData(
    reinterpret_cast<const uchar*>(imageData.data()),
    imageData.size()
  );

  QPixmap canvas(pixmap.size());
  canvas.fill(Qt::GlobalColor::transparent);

  QPainter painter(&canvas);
  painter.setRenderHint(QPainter::RenderHint::Antialiasing);

  QPainterPath path;
  path.addRoundedRect(
    QRectF(0, 0, canvas.width(), canvas.height()),
    radius,
    radius
  );

  painter.setClipPath(path);
  painter.drawPixmap(0, 0, pixmap); // Draw the other pixmap onto the transparent grid

  QPen pen(QColor(QString::fromStdString(colors::color5)));
  pen.setWidth(5);

  painter.setPen(pen);
  painter.setBrush(Qt::BrushStyle::NoBrush);

  QPainterPath borderPath; // Draw the rounded edges
  borderPath.addRoundedRect(
    QRectF(1, 1, canvas.width() - 2, canvas.height() - 2),
    radius,
    radius
  );

  painter.drawPath(borderPath);
  painter.end();

  return canvas;
}