/****************************************************************************
** Meta object code from reading C++ file 'camera.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.9)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "modules/camera/camera.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'camera.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.9. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_Camera_t {
    QByteArrayData data[21];
    char stringdata0[258];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Camera_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Camera_t qt_meta_stringdata_Camera = {
    {
QT_MOC_LITERAL(0, 0, 6), // "Camera"
QT_MOC_LITERAL(1, 7, 13), // "frameCaptured"
QT_MOC_LITERAL(2, 21, 0), // ""
QT_MOC_LITERAL(3, 22, 5), // "frame"
QT_MOC_LITERAL(4, 28, 12), // "stateChanged"
QT_MOC_LITERAL(5, 41, 11), // "CameraState"
QT_MOC_LITERAL(6, 53, 5), // "state"
QT_MOC_LITERAL(7, 59, 5), // "error"
QT_MOC_LITERAL(8, 65, 7), // "message"
QT_MOC_LITERAL(9, 73, 18), // "switchedToTestMode"
QT_MOC_LITERAL(10, 92, 6), // "reason"
QT_MOC_LITERAL(11, 99, 20), // "switchedToRealCamera"
QT_MOC_LITERAL(12, 120, 10), // "devicePath"
QT_MOC_LITERAL(13, 131, 18), // "onTestFrameTimeout"
QT_MOC_LITERAL(14, 150, 22), // "tryReconnectRealCamera"
QT_MOC_LITERAL(15, 173, 14), // "onBackendFrame"
QT_MOC_LITERAL(16, 188, 14), // "onBackendError"
QT_MOC_LITERAL(17, 203, 13), // "State_Stopped"
QT_MOC_LITERAL(18, 217, 14), // "State_Starting"
QT_MOC_LITERAL(19, 232, 13), // "State_Running"
QT_MOC_LITERAL(20, 246, 11) // "State_Error"

    },
    "Camera\0frameCaptured\0\0frame\0stateChanged\0"
    "CameraState\0state\0error\0message\0"
    "switchedToTestMode\0reason\0"
    "switchedToRealCamera\0devicePath\0"
    "onTestFrameTimeout\0tryReconnectRealCamera\0"
    "onBackendFrame\0onBackendError\0"
    "State_Stopped\0State_Starting\0State_Running\0"
    "State_Error"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Camera[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       1,   82, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   59,    2, 0x06 /* Public */,
       4,    1,   62,    2, 0x06 /* Public */,
       7,    1,   65,    2, 0x06 /* Public */,
       9,    1,   68,    2, 0x06 /* Public */,
      11,    1,   71,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      13,    0,   74,    2, 0x08 /* Private */,
      14,    0,   75,    2, 0x08 /* Private */,
      15,    1,   76,    2, 0x08 /* Private */,
      16,    1,   79,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QImage,    3,
    QMetaType::Void, 0x80000000 | 5,    6,
    QMetaType::Void, QMetaType::QString,    8,
    QMetaType::Void, QMetaType::QString,   10,
    QMetaType::Void, QMetaType::QString,   12,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QImage,    3,
    QMetaType::Void, QMetaType::QString,    8,

 // enums: name, alias, flags, count, data
       5,    5, 0x0,    4,   87,

 // enum data: key, value
      17, uint(Camera::State_Stopped),
      18, uint(Camera::State_Starting),
      19, uint(Camera::State_Running),
      20, uint(Camera::State_Error),

       0        // eod
};

void Camera::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Camera *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->frameCaptured((*reinterpret_cast< const QImage(*)>(_a[1]))); break;
        case 1: _t->stateChanged((*reinterpret_cast< CameraState(*)>(_a[1]))); break;
        case 2: _t->error((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 3: _t->switchedToTestMode((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 4: _t->switchedToRealCamera((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 5: _t->onTestFrameTimeout(); break;
        case 6: _t->tryReconnectRealCamera(); break;
        case 7: _t->onBackendFrame((*reinterpret_cast< const QImage(*)>(_a[1]))); break;
        case 8: _t->onBackendError((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Camera::*)(const QImage & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Camera::frameCaptured)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (Camera::*)(CameraState );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Camera::stateChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (Camera::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Camera::error)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (Camera::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Camera::switchedToTestMode)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (Camera::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Camera::switchedToRealCamera)) {
                *result = 4;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject Camera::staticMetaObject = { {
    &QObject::staticMetaObject,
    qt_meta_stringdata_Camera.data,
    qt_meta_data_Camera,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *Camera::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Camera::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Camera.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Camera::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void Camera::frameCaptured(const QImage & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void Camera::stateChanged(CameraState _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void Camera::error(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void Camera::switchedToTestMode(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void Camera::switchedToRealCamera(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
