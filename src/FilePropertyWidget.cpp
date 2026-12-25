#include "FilePropertyWidget.h"
#include "ui_FilePropertyWidget.h"

FilePropertyWidget::FilePropertyWidget(QWidget *parent) :
	QWidget(parent),
	ui(new Ui::FilePropertyWidget)
{
	ui->setupUi(this);
}

FilePropertyWidget::~FilePropertyWidget()
{
	delete ui;
}

FilePropertyWidget::Property FilePropertyWidget::property() const
{
	return property_;
}

void FilePropertyWidget::setProperty(const Property &newProperty)
{
	property_ = newProperty;
	ui->lineEdit_name->setText(property_.name);
	ui->lineEdit_type_of_file->setText(property_.type_of_file);
	ui->lineEdit_location->setText(property_.location);
	ui->lineEdit_size->setText(QString::number(property_.size));
	ui->lineEdit_size_on_disk->setText(property_.size_on_disk
		? QString::number(*property_.size_on_disk) : tr("Unavailable"));
	ui->lineEdit_created->setText(property_.created.toString());
	ui->lineEdit_modified->setText(property_.modified.toString());
	ui->lineEdit_accessed->setText(property_.accessed.toString());
}

void FilePropertyWidget::setImage(QImage const &image)
{
	ui->widget_icon->setImage(image);
}



