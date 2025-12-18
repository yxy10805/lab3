QT       += core gui sql widgets  # 核心模块：sql（数据库）、widgets（界面组件）
TARGET = HospitalManagementSystem  # 项目名称
TEMPLATE = app  # 应用程序类型

# 源文件（.cpp）：包含所有业务逻辑文件
SOURCES += main.cpp \
           mainwindow.cpp \
           loginwidget.cpp \
           patientwidget.cpp \
           databasemanager.cpp \
           patientmodel.cpp \
           customdelegate.cpp

# 头文件（.h）：包含所有类声明
HEADERS  += mainwindow.h \
            loginwidget.h \
            patientwidget.h \
            databasemanager.h \
            patientmodel.h \
            customdelegate.h

# 关键：添加 UI 文件（.ui），Qt 会自动通过 uic 工具生成 ui_xxx.h
FORMS    += loginwidget.ui \
            patientwidget.ui \
            patientdialog.ui

# 资源文件（若后续添加图片等资源，可在这里配置，当前实验无需）
RESOURCES +=

# 可选：指定生成目录（默认即可，无需修改）
DESTDIR = ./bin
MOC_DIR = ./moc
UIC_DIR = ./ui
RCC_DIR = ./rcc