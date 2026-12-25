#ifndef FILEPROPERTYDIALOG_H
#define FILEPROPERTYDIALOG_H

#include "FilePropertyWidget.h"
#include "ThumbnailLoader.h"

#include <QDialog>

namespace Ui {
class FilePropertyDialog;
}

class FilePropertyDialog : public QDialog {
	Q_OBJECT
public:
	using Property = FilePropertyWidget::Property;
private:
	QString path_;
public:
	explicit FilePropertyDialog(QWidget *parent = nullptr);
	~FilePropertyDialog();
	
	Property property() const;
	void setProperty(const Property &newProperty);
	void setImage(QImage const &image);
	
private slots:
	void onPushButton_3Clicked();
public:
	void thumbnailReady(std::shared_ptr<ThumbnailLoader::Entiry> entity);
	
private:
	Ui::FilePropertyDialog *ui;
	void updateThumbnail();
};

#endif // FILEPROPERTYDIALOG_H
