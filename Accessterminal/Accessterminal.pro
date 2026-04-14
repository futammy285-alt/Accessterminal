QT += core gui widgets multimedia multimediawidgets

CONFIG += c++11
DEFINES += QT_DEPRECATED_WARNINGS

TARGET = Accessterminal
TEMPLATE = app

SOURCES += \
    main.cpp \
    widget.cpp \
    modules/camera/camera.cpp \
    modules/camera/camera_v4l2.cpp \
    modules/face_recognition/face_recognition.cpp \
    modules/face_recognition/face_recognition_opencv.cpp \
    modules/finger_recognition/finger_recognition.cpp \
    modules/user_manager/user_manager.cpp \
    modules/call_manager/call_manager.cpp \
    modules/lock_manager/lock_manager.cpp \
    modules/power_manager/power_manager.cpp \
    modules/voice_manager/voice_manager.cpp \
    modules/voice_manager/voice_manager_alsa.cpp

HEADERS += \
    widget.h \
    modules/camera/camera.h \
    modules/camera/camera_v4l2.h \
    modules/face_recognition/face_recognition.h \
    modules/face_recognition/face_recognition_opencv.h \
    modules/finger_recognition/finger_recognition.h \
    modules/user_manager/user_manager.h \
    modules/call_manager/call_manager.h \
    modules/lock_manager/lock_manager.h \
    modules/power_manager/power_manager.h \
    modules/voice_manager/voice_manager.h \
    modules/voice_manager/voice_manager_alsa.h

FORMS += \
    widget.ui

RESOURCES += \
    pics.qrc

# 只保留业务相关的 include/lib
TARGET_SYSROOT = /home/zhiwan/t113/Tina-Linux/out/t113-zhiwan_v1/staging_dir/target
OPENCV_ROOT    = /home/zhiwan/cprogrammer/camera/opencv/_install

INCLUDEPATH += \
    $$TARGET_SYSROOT/usr/include \
    $$TARGET_SYSROOT/include \
    $$OPENCV_ROOT/include/opencv4

DEPENDPATH += \
    $$TARGET_SYSROOT/usr/include \
    $$TARGET_SYSROOT/include \
    $$OPENCV_ROOT/include/opencv4

LIBS += \
    $$OPENCV_ROOT/lib/libopencv_core.so \
    $$OPENCV_ROOT/lib/libopencv_imgproc.so \
    $$OPENCV_ROOT/lib/libopencv_highgui.so \
    $$OPENCV_ROOT/lib/libopencv_objdetect.so \
    $$OPENCV_ROOT/lib/libopencv_imgcodecs.so \
    $$OPENCV_ROOT/lib/libopencv_videoio.so

LIBS += $$TARGET_SYSROOT/usr/lib/libasound.so.2.0.0

QMAKE_LFLAGS += -Wl,-rpath-link,$$OPENCV_ROOT/lib
QMAKE_LFLAGS += -Wl,-rpath-link,$$TARGET_SYSROOT/usr/lib
QMAKE_LFLAGS += -Wl,-rpath-link,$$TARGET_SYSROOT/lib

