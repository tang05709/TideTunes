#pragma once

#include <QtWidgets/QWidget>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QToolButton>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QListWidget>
#include <QProgressBar>
#include "ui_TideTunes.h"

class TideTunes : public QWidget
{
    Q_OBJECT

public:
    TideTunes(QWidget *parent = nullptr);
    ~TideTunes();

private:
    Ui::TideTunesClass ui;

    // 托盘
    QSystemTrayIcon* trayIcon = nullptr;
    QMenu* trayMenu = nullptr;
    // 显示主窗口
    QAction* showAction = nullptr;
    // 退出程序
    QAction* quitAction = nullptr;
    // 播放列表
    QListWidget* playlistWidget = nullptr;
	// 当前播放的音乐索引
    int currentMusicIndex = 0;
    // 音乐播放器
	QMediaPlayer* player = nullptr;
    QAudioOutput* audioOutput = nullptr;
    // 播放进度
    QProgressBar* progressBar = nullptr;
    // 打开音乐文件夹按钮
    QToolButton* menuButton = nullptr;
    // 播放
    QToolButton* playButton = nullptr;
    // 上一曲
    QToolButton* prevButton = nullptr;
    // 下一曲
    QToolButton* nextButton = nullptr;
    // 关闭按钮
    QToolButton* closeButton = nullptr;
    // 最小化按钮
    QToolButton* minimizeButton = nullptr;

protected:
	void paintEvent(QPaintEvent* event) override;

private:
	void initUI();
    // 初始化托盘
    void initTrayIcon();
    // 托盘图标点击事件
    void on_trayIconActivated(QSystemTrayIcon::ActivationReason reason);
	// 加载音乐列表
    void loadMusics();
    // 更改播放方式，顺序或随机
    void updatePlayMode();
    // 更新播放状态
    void updatePlayStatus();
	// 音乐状态改变事件
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);
    // 列表项改变
    void musicItemChanged(QListWidgetItem* item);
    // 上一曲
    void prevMusicItem();
    // 下一曲
    void nextMusicItem();
    // 更新播放
    void updatePlay();
    // 获取进度条长度
    void getMp3Length(qint64 duration);
    // 更新进度条
	void updateProgress(qint64 position);
    // 显示
    void showApp();
    // 隐藏
    void hideToTray();
    // 退出
    void quitApp();


};

