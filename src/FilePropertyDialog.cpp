#include "FilePropertyDialog.h"
#include "ui_FilePropertyDialog.h"
#include "ApplicationGlobal.h"
#include "MainWindow.h"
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
	path_ = newProperty.path;
	updateThumbnail();
}

void FilePropertyDialog::setImage(const QImage &image)
{
	ui->widget->setImage(image);
}


void FilePropertyDialog::onPushButton_3Clicked()
{
	
}

void FilePropertyDialog::updateThumbnail()
{
	auto opt = global->mainwindow->queryThumbnail(path_);
	if (opt) {
		ui->widget->setImage(*opt);
	} else {
		ui->widget->setImage({});
	}
}



void FilePropertyDialog::thumbnailReady(std::shared_ptr<ThumbnailLoader::Entiry> entity)
{
	qDebug() << Q_FUNC_INFO;
	updateThumbnail();
}

