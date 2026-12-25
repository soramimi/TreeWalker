#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QFileInfo>
#include <QMainWindow>
#include <QUrl>
#include <functional>
#include "AbstractFileSystemProvider.h"
#include "FileItemModel.h"
#include "FolderTreeView.h"
#include "ThumbnailLoader.h"
#include "FileTransfer.h"
#include "TransferJob.h"

namespace Ui {
class MainWindow;
}

class ApplicationSettings;

class QFileInfo;
class QTreeWidget;
class QTableWidgetItem;
class FolderTreeView;

#ifdef Q_OS_WIN
struct IShellFolder;
#endif

using add_tree_child_fn_r = std::function<void(FolderTreeItem *parent, FolderTreeItem *item)>;

struct LocationData {
	FileItemModel::Kind kind = FileItemModel::Kind::File;
	ItemIdList iidl;
	QString path;
	std::vector<FileInfo2> files;
	bool isDir() const
	{
		return kind == FileItemModel::Kind::Directory || kind == FileItemModel::Kind::SubDirectory || kind == FileItemModel::Kind::NotPermittedDirectory;
	}
	bool isPermitted() const
	{
		return kind != FileItemModel::Kind::NotPermittedDirectory;
	}
	bool operator == (LocationData const &r) const
	{
		return kind == r.kind && iidl == r.iidl && path == r.path;
	}
	bool operator != (LocationData const &r) const
	{
		return !operator == (r);
	}
};
Q_DECLARE_METATYPE(LocationData)

struct BookmarkProperty {
	QString name;
	QString location;
};
Q_DECLARE_METATYPE(BookmarkProperty)

// Backend captures own their resources and may outlive the window.
using FetchLocationFunction = std::function<LocationData(LocationData, std::function<bool()> const &)>;

class MainWindow : public QMainWindow {
	Q_OBJECT
	friend class MyApplication;
	friend class FetchLocationThread;
	friend class P1RegressionTest;
	friend class FileOpenTests;
	friend class SpecialLocationTests;
private:
	struct Private;
	Private *m;
public:
	explicit MainWindow(QWidget *parent = 0, FetchLocationFunction fetcher = {}, ThumbnailLoader::LoadFunction thumbnail_load = {}, FetchLocationFunction tree_fetcher = {}, std::function<bool(QUrl const &)> file_launcher = {});
	~MainWindow();
	
	enum ViewMode {
		List,
		Thumbnail,
	};
	
	enum class FilterTarget {
		FolderTreeSearch,
		FileListViewSearch,
		ThumbnailViewSearch,
	};
	
	ViewMode viewmode() const;
	void setViewMode(ViewMode mode);
	
	QString location(FolderTreeItem const *item) const;
	QString currentLocation() const;
	QString currentFilePath();
	bool isAddressBarVisible() const;
	void setAddressBarVisible(bool visible);
	void toggleBookbarkBarVisible();
public:
	void reloadContents();
	void setStatusBarText(const QString &text);
	std::vector<FileInfo2> windowsMyComputerFiles();
	QImage queryThumbnail(FileInfo2 const &info);
	void setFocusFolderTree();
	void setFocusItemsView();
	FileItemModel *fileitemmodel();
	QIcon getIcon(const FileInfo2 &info);
	
public:
	struct LocationInfo {
		enum Kind {
			Invalid,
			File,
			Directory,
			ShellFolder,
			BookmarkFolder,
			Computer,
		};
		Kind kind = Invalid;
		QString location;
		std::string_view prefix;
		
		operator bool () const
		{
			return kind != Invalid;
		}
	};
	LocationInfo locationInfo(QString loc) const;
	LocationInfo locationInfo(FolderTreeItem *item) const;
	bool isDir(FolderTreeItem *item) const;
private:
	void clearIconCache();
	void copySelection(bool cut);
	void copyPaths(QStringList const &paths, bool cut);
	void showItemContextMenu(QAbstractItemView *view, QPoint const &pos);
	void refreshAfterItemOperation();
	void pasteSelection();
	void refreshAfterTransfer(filetransfer::Request const &request, filetransfer::Results const &results);
	void refreshTransferredTrees();
	void startTransfer(filetransfer::Request request, QString const &clipboard_token = {});
private slots:
	void onHotKey(size_t id);
	void onRefreshFileListDone(const LocationData &loc);
	void onRename();
	void on_action_edit_sttings_triggered();
	void on_action_test_triggered();
	void on_action_view_detailed_triggered();
	void on_action_view_thumbnails_triggered();
	void on_treeView_currentItemChanged(FolderTreeItem *current, FolderTreeItem *previous);
private:
	void updateFileView();
	void updateViews();
	void restoreReloadSelection();
private:
	Ui::MainWindow *ui;
	QString typeText(const FileInfo2 &info);
	QString modifiedText(const FileInfo2 &info);
	QString sizeText(const FileInfo2 &info);
	QString nameText(const FileInfo2 &info);
	
	void makeTree(FolderTreeItem *parent);
	void applyTreeResult(LocationData const &result, quint64 generation, quint64 revision);
	void fetchSubFolders(FolderTreeItem *parent = {}, bool check_placeholder = true);
	
	FolderTreeItem *findBookmarkTreeItem(QString const &path, FolderTreeItem *item);
#ifdef Q_OS_WIN
	FolderTreeItem *openDirWindows(const ItemIdList &iidl);
#else
	FolderTreeItem *openDirPosix(const ItemIdList &iidl);
#endif
	bool hiddenFilesVisible() const;
	void fetchBookmarks(QString const &sourcePath = {});
	void makeBookmarkMap(const QString &path, QJsonValue v, int depth, FolderTreeItem *parent);

	void openDir(const ItemIdList &iidl, bool retry = false);
	void openTableItem(const QModelIndex &index);
	void openFileWithConfirmation(QString const &path);
	void refreshFileList2(const LocationData &loc, bool force);
	bool renamePath(QString const &path, QString const &name);
	bool createFolder(QString const &name);
	void renameFile(const QString &path);
	void renameFolder(const QString &location);
	void setAppSettings(const ApplicationSettings &appsettings);
	void setHiddenFilesVisible(bool f);
	void setTreeViewSubDirItemData(FolderTreeItem *rootitem, const FileInfo2 &info);
	void moveToParent();
	QString currentPath() const;
	ItemIdList currentIIDL() const;
	void setCurrentDir(const QString &dir);
	void toggleTreeItemExpansion();
	FolderTreeItem *makeTreeCompletely();
	void setCurrentIIDL(ItemIdList iidl);
	void addPlaceholder(FolderTreeItem *item);
	void updateCurrentFolder();
	
	bool appendCharToFilterText(const QString &add, MainWindow::FilterTarget ft);
	QString getIncrementalSearchText() const;
	void setIncrementalSearchText(const QString &text);
	MainWindow::FilterTarget filtertarget() const;
	void updateStatusBarText();
	void updateStatusBarText2();
	
	bool isIncrementalSearching() const;
	void clearFileItems();
	void clearAllFilters();
	bool handleTabKeyPressed();
	void fileProperty(const QModelIndex &index);
protected:
	bool acceptKeyEvent(QKeyEvent *event);
	bool eventFilter(QObject *watched, QEvent *event);
	void keyPressEvent(QKeyEvent *);
signals:
	void transferFinished();
private slots:
	void thumbnailReady(std::shared_ptr<ThumbnailLoader::Entiry> entity);
	void on_action_view_hide_item_triggered();
	void on_treeView_itemExpanded(FolderTreeItem *item);
	
	// QObject interface
	void on_treeView_collapsed(const QModelIndex &index);
#ifdef Q_OS_WIN
	void onNetworkFilesChanged();
	void updateNetworkTree();
#endif
public:
	void openBookmark(BookmarkProperty prop)
	{
		openDir(prop.location);
	}
	
	std::optional<QImage> queryThumbnail(QString path);
};

class VirtualFileSystem {
public:
};

#endif // MAINWINDOW_H
