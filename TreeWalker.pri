QT += core gui widgets svg

TEMPLATE = app
CONFIG += $$CPP_STD

INCLUDEPATH += $$PWD/src
INCLUDEPATH += $$PWD/../QtDarkStyle

INCLUDEPATH += $$PWD/subprojects/IncrementalSearchPlugin/src/

win32:LIBS += -lcomctl32 -luser32 -lole32 -lgdi32 -lshell32

SOURCES += \
	$$PWD/src/FileItemModel.cpp \
	$$PWD/src/FileTableView.cpp \
	$$PWD/src/FolderTreeView.cpp \
	$$PWD/src/IncrementalSearchHelper.cpp \
	$$PWD/src/ItemIdList.cpp \
	$$PWD/src/LoadPlugin.cpp \
	$$PWD/src/MyListWidget.cpp \
	$$PWD/src/SimpleImageWidget.cpp \
	$$PWD/src/ThumbnailLoader.cpp \
	$$PWD/src/ThumbnailView.cpp \
	$$PWD/src/common/AbstractSimpleIO.cpp \
	$$PWD/src/common/npos.cpp \
	$$PWD/src/common/qmisc.cpp \
	$$PWD/src/common/realpath.cpp \
	$$PWD/src/common/unicode_conversion.cpp \
	$$PWD/src/common/urlencode.cpp \
	$$PWD/src/darktheme/DarkStyle.cpp \
	$$PWD/src/darktheme/LightStyle.cpp \
	$$PWD/src/darktheme/MyCommonStyle.cpp \
	$$PWD/src/darktheme/NinePatch.cpp \
	$$PWD/src/darktheme/TraditionalWindowsStyleTreeControl.cpp \
	$$PWD/src/common/misc.cpp \
	$$PWD/src/common/q/DateTime.cpp \
	$$PWD/src/common/q/Dir.cpp \
	$$PWD/src/common/q/DirIterator.cpp \
	$$PWD/src/common/q/FileInfo.cpp \
	$$PWD/subprojects/IncrementalSearchPlugin/src/IncrementalSearchInterface.cpp \
	src/AbstractFileSystemProvider.cpp \
	src/AbstractSettingForm.cpp \
	src/ApplicationGlobal.cpp \
	src/ApplicationSettings.cpp \
	src/BasicFileSystemProvider.cpp \
	src/BookmarkToolButton.cpp \
	src/FetchLocationThread.cpp \
	src/MainWindow.cpp \
	src/MySettings.cpp \
	src/ReadOnlyLineEdit.cpp \
	src/ReadOnlyPlainTextEdit.cpp \
	src/RenameDialog.cpp \
	src/SettingExampleForm.cpp \
	src/SettingGeneralForm.cpp \
	src/SettingsDialog.cpp \
	src/StatusLabel.cpp \
	src/charvec.cpp \
	src/Theme.cpp \
	src/main.cpp

HEADERS += \
	$$PWD/src/SimpleImageWidget.h \
	$$PWD/src/WorkerThread.h \
	$$PWD/src/FileItemModel.h \
	$$PWD/src/FileTableView.h \
	$$PWD/src/FolderTreeView.h \
	$$PWD/src/IncrementalSearchHelper.h \
	$$PWD/src/ItemIdList.h \
	$$PWD/src/LoadPlugin.h \
	$$PWD/src/MyListWidget.h \
	$$PWD/src/ThumbnailLoader.h \
	$$PWD/src/ThumbnailView.h \
	$$PWD/src/common/AbstractSimpleIO.h \
	$$PWD/src/common/base64.h \
	$$PWD/src/common/charvec.h \
	$$PWD/src/common/crc32.h \
	$$PWD/src/common/fmt.h \
	$$PWD/src/common/htmlencode.h \
	$$PWD/src/common/joinpath.h \
	$$PWD/src/common/jstream.h \
	$$PWD/src/common/npos.h \
	$$PWD/src/common/qmisc.h \
	$$PWD/src/common/realpath.h \
	$$PWD/src/common/str.h \
	$$PWD/src/common/strformat.h \
	$$PWD/src/common/unicode_conversion.h \
	$$PWD/src/common/urlencode.h \
	$$PWD/src/darktheme/DarkStyle.h \
	$$PWD/src/darktheme/LightStyle.h \
	$$PWD/src/darktheme/MyCommonStyle.h \
	$$PWD/src/darktheme/NinePatch.h \
	$$PWD/src/darktheme/TraditionalWindowsStyleTreeControl.h \
	$$PWD/src/darktheme/darkstylehelper.i \
	$$PWD/src/common/misc.h \
	$$PWD/src/common/q/DateTime.h \
	$$PWD/src/common/q/Dir.h \
	$$PWD/src/common/q/DirIterator.h \
	$$PWD/src/common/q/FileInfo.h \
	$$PWD/src/common/q/helper.h \
	$$PWD/src/xdg.h \
	$$PWD/subprojects/IncrementalSearchPlugin/src/IncrementalSearchInterface.h \
	MyTreeWidget.h \
	src/AbstractFileSystemProvider.h \
	src/AbstractSettingForm.h \
	src/ApplicationGlobal.h \
	src/ApplicationSettings.h \
	src/BasicFileSystemProvider.h \
	src/BookmarkToolButton.h \
	src/FetchLocationThread.h \
	src/MainWindow.h \
	src/MySettings.h \
	src/ReadOnlyLineEdit.h \
	src/ReadOnlyPlainTextEdit.h \
	src/RenameDialog.h \
	src/SettingExampleForm.h \
	src/SettingGeneralForm.h \
	src/SettingsDialog.h \
	src/StatusLabel.h \
	src/charvec.h \
	src/Theme.h \
	src/jstream.h

FORMS += \
	src/MainWindow.ui \
	src/RenameDialog.ui \
	src/SettingExampleForm.ui \
	src/SettingGeneralForm.ui \
	src/SettingsDialog.ui

win32:SOURCES += src/WindowsFileSystemProvider.cpp \
	$$PWD/src/NetworkDiscoveryThread.cpp \
	$$PWD/src/common/wstring.cpp \
	src/WindowsShellAPI.cpp
win32:HEADERS += src/WindowsFileSystemProvider.h \
	$$PWD/src/NetworkDiscoveryThread.h \
	$$PWD/src/common/wstring.h \
	src/WindowsShellAPI.h

win32:HEADERS += $$PWD/src/WindowsCom.h

!win32:SOURCES += \
	$$PWD/src/xdg.cpp

!win32:HEADERS += \
	$$PWD/src/xdg.h

RESOURCES += \
	src/resources/resources.qrc

SOURCES += $$PWD/src/FileTransfer.cpp
HEADERS += $$PWD/src/FileTransfer.h
SOURCES += $$PWD/src/TransferJob.cpp
HEADERS += $$PWD/src/TransferJob.h
SOURCES += $$PWD/src/TransferClipboard.cpp
HEADERS += $$PWD/src/TransferClipboard.h
SOURCES += $$PWD/src/TransferDrag.cpp
HEADERS += $$PWD/src/TransferDrag.h

FORMS += \
	$$PWD/src/FilePropertyDialog.ui \
	$$PWD/src/FilePropertyWidget.ui

HEADERS += \
	$$PWD/src/FilePropertyDialog.h \
	$$PWD/src/FilePropertyWidget.h

SOURCES += \
	$$PWD/src/FilePropertyDialog.cpp \
	$$PWD/src/FilePropertyWidget.cpp

