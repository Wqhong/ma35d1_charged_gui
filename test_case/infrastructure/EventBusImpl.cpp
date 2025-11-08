#include "../../src/infrastructure/eventbus/EventBus.h"

// 为使用Q_GADGET的Event类提供必要的实现
// 由于Event类是Q_GADGET而非Q_OBJECT，只需要提供基本的元对象信息

// 为Event类定义元对象字符串表
static const uint qt_meta_data_Event[] = {
    8,       // revision
    0,       // classname
    0, 0,    // classinfo
    0, 0,    // methods
    0, 0,    // properties
    0, 0,    // enums/sets
    0, 0,    // constructors
    0,       // flags
    0,       // signalCount
};

static const char qt_meta_stringdata_Event[] = {
    "Event\\0"
};

// 定义Event类的元对象
const QMetaObject Event::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_Event, 
      qt_meta_data_Event, nullptr, nullptr, nullptr }
};

// 实现metaObject方法
const QMetaObject *Event::metaObject() const
{
    return &staticMetaObject;
}

// 实现qt_metacall方法
int Event::qt_metacall(QMetaObject::Call call, int id, void **argv)
{
    Q_UNUSED(call);
    Q_UNUSED(id);
    Q_UNUSED(argv);
    return -1;
}