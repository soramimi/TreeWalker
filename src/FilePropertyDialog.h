#ifndef FILEPROPERTYDIALOG_H
#define FILEPROPERTYDIALOG_H

#include "FilePropertyWidget.h"

#include <QDialog>

namespace Ui {
class FilePropertyDialog;
}

class FilePropertyDialog : public QDialog {
	Q_OBJECT
public:
	using Property = FilePropertyWidget::Property;
	explicit FilePropertyDialog(QWidget *parent = nullptr);
	~FilePropertyDialog();
	
	Property property() const;
	void setProperty(const Property &newProperty);
	void setImage(QImage const &image);
	
private slots:
	void onPushButton_3Clicked();
	
private:
	Ui::FilePropertyDialog *ui;
};

#endif // FILEPROPERTYDIALOG_H
