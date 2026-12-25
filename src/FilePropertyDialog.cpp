#include "FilePropertyDialog.h"
#include "ui_FilePropertyDialog.h"

FilePropertyDialog::FilePropertyDialog(QWidget *parent)
	: QDialog(parent)
	, ui(new Ui::FilePropertyDialog)
{
	ui->setupUi(this);
	connect(ui->pushButton_3, &QPushButton::clicked, this, &FilePropertyDialog::onPushButton_3Clicked);
}

FilePropertyDialog::~FilePropertyDialog()
{
	delete ui;
}

FilePropertyDialog::Property FilePropertyDialog::property() const
{
	return ui->widget->property();
}

void FilePropertyDialog::setProperty(const Property &newProperty)
{
	ui->widget->setProperty(newProperty);
}

void FilePropertyDialog::setImage(const QImage &image)
{
	ui->widget->setImage(image);
}


void FilePropertyDialog::onPushButton_3Clicked()
{
	
}
