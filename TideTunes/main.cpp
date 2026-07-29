#include <QFile>
#include "TideTunes.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    // 加载qss样式文件
	QFile styleFile(":/TideTunes/Resource/app.qss");
	if (styleFile.open(QFile::ReadOnly)) {
		QString styleSheet = QLatin1String(styleFile.readAll());
		app.setStyleSheet(styleSheet);
		styleFile.close();
	}
	
    TideTunes window;
    window.show();
    return app.exec();
}
