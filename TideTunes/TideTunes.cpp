#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QDir>
#include <QFileDialog>
#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <QDebug>
#include "TideTunes.h"

TideTunes::TideTunes(QWidget *parent)
    : QWidget(parent)
{
    ui.setupUi(this);
	setWindowFlags(Qt::FramelessWindowHint); // 去除窗口边框
    // 设置使用自定义背景
	setAttribute(Qt::WA_TranslucentBackground, true);
	// 禁用自动填充背景，以便使用自定义绘制
    setAutoFillBackground(false);
	// 设置内容边距，用于消除边框锯齿
	setContentsMargins(2, 2, 2, 2); 

	initUI();
	initTrayIcon();
}

TideTunes::~TideTunes()
{}

void TideTunes::paintEvent(QPaintEvent * event)
{
    QPainter painter(this);
	painter.setRenderHint(QPainter::Antialiasing, true);

    // 创建渐变-用于边框
	QLinearGradient borderGradient(rect().topRight(), rect().bottomLeft());
	borderGradient.setColorAt(0, QColor(251, 91, 243)); // 粉色
	borderGradient.setColorAt(1, QColor(116, 235, 255)); // 浅蓝色
	QPen borderPen(borderGradient, 5); // 使用渐变作为边框颜色，宽度为5
	borderPen.setJoinStyle(Qt::RoundJoin); // 圆角连接
	painter.setPen(borderPen); 
	QPainterPath path;
	path.addRoundedRect(contentsRect(), 30, 30); // 圆角矩形，圆角半径为40
	painter.drawPath(path); // 绘制边框

	// 画图片背景
	QPixmap background(":/TideTunes/Resource/bg.png"); // 替换为你的图片路径
	// 设置剪裁
	painter.setClipPath(path);
	painter.drawPixmap(rect(), background); // 将图片绘制到整个窗口
	
	// 背景渐变
	QLinearGradient gradient(rect().topRight(), rect().bottomLeft());
	gradient.setColorAt(0, QColor(251, 91, 243, 150)); // 紫色
	gradient.setColorAt(1, QColor(116, 235, 255, 150)); // 浅蓝色
	painter.setPen(Qt::NoPen); // 不绘制边框
	painter.setBrush(gradient);
	painter.drawRoundedRect(rect(), 30, 30);

	// 画头部
	QPainterPath headerPath;
	QRect headerBox(0, 0, rect().width(), 70);
	headerPath.addRoundedRect(headerBox, 30, 30);
	QPen headerPathPen(QColor(169, 75, 233), 3);
	painter.setPen(headerPathPen);
	painter.setBrush(Qt::NoBrush);
	painter.drawPath(headerPath);
}

void TideTunes::initUI()
{
	QVBoxLayout *mainLayout = new QVBoxLayout(this);
	
	// -------------- 头部开始 -------------------
	QHBoxLayout* headerLayout = new QHBoxLayout();
	headerLayout->setContentsMargins(10, 0, 0, 0);
	// logo
	QLabel* logoLabel = new QLabel(this);
	QPixmap logoPixmap(":/TideTunes/Resource/logo.png"); 
	logoLabel->setPixmap(logoPixmap.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation));
	headerLayout->addWidget(logoLabel);
	// 标题
	QVBoxLayout* titleLayout = new QVBoxLayout();
	QLabel* titleLabel = new QLabel("TideTunes", this);
	titleLabel->setObjectName("titleLabel");
	QString titleStr = QString::fromUtf8("潮流旋律");
	QLabel* subtitleLabel = new QLabel(titleStr, this);
	subtitleLabel->setObjectName("subtitleLabel");
	subtitleLabel->setAlignment(Qt::AlignTop);
	titleLayout->addWidget(titleLabel);
	titleLayout->addWidget(subtitleLabel);
	titleLayout->setSpacing(2);
	headerLayout->addLayout(titleLayout);

	// 最小化、关闭
	minimizeButton = new QToolButton(this);
	minimizeButton->setObjectName("minimizeButton");
	minimizeButton->setIcon(QIcon(":/TideTunes/Resource/minimize.png")); // 替换为你的最小化图标路径
	minimizeButton->setCursor(Qt::PointingHandCursor);
	connect(minimizeButton, &QToolButton::clicked, this, &TideTunes::hideToTray);
	closeButton = new QToolButton(this);
	closeButton->setObjectName("closeButton");
	closeButton->setIcon(QIcon(":/TideTunes/Resource/close.png")); // 替换为你的关闭图标路径
	closeButton->setCursor(Qt::PointingHandCursor);
	// 关闭窗口
	connect(closeButton, &QToolButton::clicked, this, &TideTunes::quitApp);
	headerLayout->addStretch();
	headerLayout->addWidget(minimizeButton);
	headerLayout->addWidget(closeButton);
	mainLayout->addLayout(headerLayout);
	// -------------- 头部结束 -------------------

	// -------------- 中间开始 -------------------
	QHBoxLayout* contentLayout = new QHBoxLayout();
	contentLayout->setContentsMargins(0, 20, 0, 0);
	// 左边是一个播放列表
	playlistWidget = new QListWidget(this);
	playlistWidget->setFixedWidth(300);
	playlistWidget->setSpacing(2);
	connect(playlistWidget, &QListWidget::itemClicked, this, &TideTunes::musicItemChanged);
	
	// 右侧包括留声机、播放控制等
	QVBoxLayout* playbackLayout = new QVBoxLayout();
	// 留声机
	QPixmap gramophonePixmap(":/TideTunes/Resource/gramophone.png");
	QLabel* gramophoneLabel = new QLabel(this);
	gramophoneLabel->setPixmap(gramophonePixmap.scaled(480, 410, Qt::KeepAspectRatio, Qt::SmoothTransformation));
	playbackLayout->addWidget(gramophoneLabel, 0, Qt::AlignHCenter);
	// 名字
	QLabel* songTitleLabel = new QLabel("Song Title - Artist Name", this);
	songTitleLabel->setObjectName("songTitleLabel");
	playbackLayout->addWidget(songTitleLabel);
	// 播放进度
	progressBar = new QProgressBar(this);
	progressBar->setRange(0, 1);
	progressBar->setValue(100); 
	progressBar->setTextVisible(false);
	progressBar->setFixedHeight(8);
	playbackLayout->addWidget(progressBar);
	// 控制按钮
	int controlButtonSize = 38;
	QHBoxLayout* controlLayout = new QHBoxLayout();
	controlLayout->setContentsMargins(50, 0, 50, 0);
	// 播放方式， 默认顺序播放，点击后切换顺序、随机
	QToolButton* playMode = new QToolButton(this);
	playMode->setIcon(QIcon(":/TideTunes/Resource/sequence.png"));
	playMode->setIconSize(QSize(controlButtonSize, controlButtonSize));
	playMode->setCursor(Qt::PointingHandCursor);
	// 上一曲
	prevButton = new QToolButton(this);
	prevButton->setIcon(QIcon(":/TideTunes/Resource/prev.png")); 
	prevButton->setIconSize(QSize(controlButtonSize, controlButtonSize));
	prevButton->setCursor(Qt::PointingHandCursor);
	connect(prevButton, &QToolButton::clicked, this, &TideTunes::prevMusicItem);
	// 播放
	playButton = new QToolButton(this);
	playButton->setIcon(QIcon(":/TideTunes/Resource/play.png")); 
	playButton->setIconSize(QSize(60, 60));
	playButton->setCursor(Qt::PointingHandCursor);
	connect(playButton, &QToolButton::clicked, this, &TideTunes::updatePlayStatus);
	// 下一曲
	nextButton = new QToolButton(this);
	nextButton->setIcon(QIcon(":/TideTunes/Resource/next.png")); 
	nextButton->setIconSize(QSize(controlButtonSize, controlButtonSize));
	nextButton->setCursor(Qt::PointingHandCursor);
	connect(nextButton, &QToolButton::clicked, this, &TideTunes::nextMusicItem);
	// 菜单
	menuButton = new QToolButton(this);
	menuButton->setIcon(QIcon(":/TideTunes/Resource/menu.png"));
	menuButton->setIconSize(QSize(controlButtonSize, controlButtonSize));
	menuButton->setCursor(Qt::PointingHandCursor);
	connect(menuButton, &QToolButton::clicked, this, &TideTunes::loadMusics);
	controlLayout->addWidget(playMode);
	controlLayout->addWidget(prevButton);
	controlLayout->addWidget(playButton);
	controlLayout->addWidget(nextButton);
	controlLayout->addWidget(menuButton);
	controlLayout->setSpacing(20);
	playbackLayout->addLayout(controlLayout);


	contentLayout->addWidget(playlistWidget);
	contentLayout->addLayout(playbackLayout);
	contentLayout->setSpacing(20);
	contentLayout->setStretch(1, 1);
	mainLayout->setStretch(1, 1);
	mainLayout->addLayout(contentLayout);
	// -------------- 中间结束 -------------------
	
	player = new QMediaPlayer(this);
	audioOutput = new QAudioOutput(this);
	// 设置音频输出
	player->setAudioOutput(audioOutput);
	connect(player, &QMediaPlayer::positionChanged, this, &TideTunes::getMp3Length);
	connect(player, &QMediaPlayer::durationChanged, this, &TideTunes::updateProgress);
}

void TideTunes::initTrayIcon()
{
	trayIcon = new QSystemTrayIcon(this);
	// 设置图标 (请确保资源文件中存在该图标，或使用绝对路径)
	trayIcon->setIcon(QIcon(":/TideTunes/Resource/logo.png"));
	trayIcon->setToolTip("TideTunes");

	// 创建托盘右键菜单
	trayMenu = new QMenu(this);
	QString mainAppStr = QString::fromUtf8("显示窗口");
	showAction = new QAction(mainAppStr, this);
	QString quitAppStr = QString::fromUtf8("退出程序");
	quitAction = new QAction(quitAppStr, this);
	trayMenu->addAction(showAction);
	trayMenu->addSeparator();
	trayMenu->addAction(quitAction);
	trayIcon->setContextMenu(trayMenu);

	connect(showAction, &QAction::triggered, this, &TideTunes::showApp);
	connect(quitAction, &QAction::triggered, this, &TideTunes::quitApp);

	// 连接托盘图标的激活信号 (如双击、单击)
	connect(trayIcon, &QSystemTrayIcon::activated, this, &TideTunes::on_trayIconActivated);

	// 显示托盘图标
	trayIcon->show();
}


void TideTunes::on_trayIconActivated(QSystemTrayIcon::ActivationReason reason)
{
	switch (reason) {
	case QSystemTrayIcon::Trigger:
		// 单击托盘图标：切换显示/隐藏状态
		if (this->isVisible()) {
			hideToTray();
		}
		else {
			showApp();
		}
		break;
	case QSystemTrayIcon::DoubleClick:
		// 双击托盘图标：始终显示
		showApp();
		break;
	default:
		break;
	}
}

void TideTunes::loadMusics()
{
	QString folderPath = QFileDialog::getExistingDirectory(
		this,
		tr("/"),
		"",
		QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
	);

	if (folderPath.isEmpty()) {
		return;
	}
	
	QDir dir(folderPath);

	// 设置过滤器：只查找文件，且扩展名为 .mp3 (不区分大小写)
	dir.setNameFilters(QStringList() << "*.mp3");
	dir.setFilter(QDir::Files | QDir::NoDotAndDotDot);

	playlistWidget->clear();
	// 获取文件信息列表
	QFileInfoList fileList = dir.entryInfoList();

	for (const QFileInfo& fileInfo : fileList) {
		QListWidgetItem* item = new QListWidgetItem(fileInfo.fileName(), playlistWidget);
		item->setData(Qt::UserRole, fileInfo.absoluteFilePath());
	}
	if (playlistWidget->count() > 0) {
		currentMusicIndex = 0;
		QString mp3Path = playlistWidget->item(currentMusicIndex)->data(Qt::UserRole).toString();
		player->setSource(QUrl::fromLocalFile(mp3Path));
		playlistWidget->item(currentMusicIndex)->setSelected(true);
		updatePlayStatus();
	}
}

void TideTunes::updatePlayMode()
{
	
}

void TideTunes::updatePlayStatus()
{
	if (playlistWidget->count() == 0) {
		return;
	}
	if (player->isPlaying()) {
		playButton->setIcon(QIcon(":/TideTunes/Resource/play.png"));
		player->pause();
	}
	else {
		playButton->setIcon(QIcon(":/TideTunes/Resource/pause.png"));
		player->play();
	}
}

void TideTunes::onMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
	if (status == QMediaPlayer::EndOfMedia) {
		// 播放结束后自动播放下一首
		if (currentMusicIndex < playlistWidget->count() - 1) {
			currentMusicIndex++;
			updatePlay();
		}
		else {
			// 列表播放完毕，重新循环
			currentMusicIndex = 0;
			updatePlay();
		}
	}
}

void TideTunes::musicItemChanged(QListWidgetItem* item)
{
	item->setSelected(true);
	QString nextFile = item->data(Qt::UserRole).toString();
	currentMusicIndex = playlistWidget->row(item);
	player->setSource(QUrl::fromLocalFile(nextFile));
	player->play();
}

void TideTunes::prevMusicItem()
{
	if (playlistWidget->count() == 0) {
		return;
	}
	if (currentMusicIndex == 0) {
		return;
	}
	currentMusicIndex -= 1;
	updatePlay();
}

void TideTunes::nextMusicItem()
{
	if (playlistWidget->count() == 0) {
		return;
	}
	if (currentMusicIndex == playlistWidget->count() - 1) {
		return;
	}
	currentMusicIndex += 1; 
	updatePlay();
}

void TideTunes::updatePlay()
{
	QString nextFile = playlistWidget->item(currentMusicIndex)->data(Qt::UserRole).toString();
	playlistWidget->item(currentMusicIndex)->setSelected(true);
	player->setSource(QUrl::fromLocalFile(nextFile));
	player->play();
}

void TideTunes::getMp3Length(qint64 duration)
{
	progressBar->setValue(duration);
}

void TideTunes::updateProgress(qint64 position)
{
	progressBar->setRange(0, position);
}

void TideTunes::showApp()
{
	this->showNormal();
}

void TideTunes::hideToTray()
{
	this->hide();
}

void TideTunes::quitApp()
{
	close();
}

