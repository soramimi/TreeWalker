#ifndef FILEPROPERTYWIDGET_H
#define FILEPROPERTYWIDGET_H

#include <QDateTime>
#include <QWidget>
#include <optional>

namespace Ui {
class FilePropertyWidget;
}

class FilePropertyWidget : public QWidget
{
	Q_OBJECT
public:
	struct Property {
		QString name;
		QString type_of_file;
		QString location;
		uint64_t size = 0;
		std::optional<quint64> size_on_disk;
		QDateTime created;
		QDateTime modified;
		QDateTime accessed;
	};
private:
	Property property_;	
public:
	explicit FilePropertyWidget(QWidget *parent = nullptr);
	~FilePropertyWidget();
	
	Property property() const;
	void setProperty(const Property &newProperty);
	void setImage(const QImage &image);
	
private:
	Ui::FilePropertyWidget *ui;
};

#endif // FILEPROPERTYWIDGET_H
