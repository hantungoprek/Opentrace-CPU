/****************************************************************************
** Meta object code from reading C++ file 'history_widget.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/ui/history/history_widget.hpp"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'history_widget.hpp' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.5.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEhistorySCOPEHistoryWidgetENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEhistorySCOPEHistoryWidgetENDCLASS = QtMocHelpers::stringData(
    "cpu_benchmark::ui::history::HistoryWidget",
    "view_result_requested",
    "",
    "cpu_benchmark::core::benchmark::BenchmarkSessionResult",
    "result",
    "cpu_benchmark::core::system::SystemSummary",
    "sys_info",
    "clear_history",
    "handle_row_double_clicked",
    "row",
    "column"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEhistorySCOPEHistoryWidgetENDCLASS_t {
    uint offsetsAndSizes[22];
    char stringdata0[42];
    char stringdata1[22];
    char stringdata2[1];
    char stringdata3[55];
    char stringdata4[7];
    char stringdata5[43];
    char stringdata6[9];
    char stringdata7[14];
    char stringdata8[26];
    char stringdata9[4];
    char stringdata10[7];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEhistorySCOPEHistoryWidgetENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEhistorySCOPEHistoryWidgetENDCLASS_t qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEhistorySCOPEHistoryWidgetENDCLASS = {
    {
        QT_MOC_LITERAL(0, 41),  // "cpu_benchmark::ui::history::H..."
        QT_MOC_LITERAL(42, 21),  // "view_result_requested"
        QT_MOC_LITERAL(64, 0),  // ""
        QT_MOC_LITERAL(65, 54),  // "cpu_benchmark::core::benchmar..."
        QT_MOC_LITERAL(120, 6),  // "result"
        QT_MOC_LITERAL(127, 42),  // "cpu_benchmark::core::system::..."
        QT_MOC_LITERAL(170, 8),  // "sys_info"
        QT_MOC_LITERAL(179, 13),  // "clear_history"
        QT_MOC_LITERAL(193, 25),  // "handle_row_double_clicked"
        QT_MOC_LITERAL(219, 3),  // "row"
        QT_MOC_LITERAL(223, 6)   // "column"
    },
    "cpu_benchmark::ui::history::HistoryWidget",
    "view_result_requested",
    "",
    "cpu_benchmark::core::benchmark::BenchmarkSessionResult",
    "result",
    "cpu_benchmark::core::system::SystemSummary",
    "sys_info",
    "clear_history",
    "handle_row_double_clicked",
    "row",
    "column"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASScpu_benchmarkSCOPEuiSCOPEhistorySCOPEHistoryWidgetENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    2,   32,    2, 0x06,    1 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       7,    0,   37,    2, 0x08,    4 /* Private */,
       8,    2,   38,    2, 0x08,    5 /* Private */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3, 0x80000000 | 5,    4,    6,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,    9,   10,

       0        // eod
};

Q_CONSTINIT const QMetaObject cpu_benchmark::ui::history::HistoryWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEhistorySCOPEHistoryWidgetENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASScpu_benchmarkSCOPEuiSCOPEhistorySCOPEHistoryWidgetENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEhistorySCOPEHistoryWidgetENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<HistoryWidget, std::true_type>,
        // method 'view_result_requested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const cpu_benchmark::core::benchmark::BenchmarkSessionResult &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const cpu_benchmark::core::system::SystemSummary &, std::false_type>,
        // method 'clear_history'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'handle_row_double_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>
    >,
    nullptr
} };

void cpu_benchmark::ui::history::HistoryWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<HistoryWidget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->view_result_requested((*reinterpret_cast< std::add_pointer_t<cpu_benchmark::core::benchmark::BenchmarkSessionResult>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<cpu_benchmark::core::system::SystemSummary>>(_a[2]))); break;
        case 1: _t->clear_history(); break;
        case 2: _t->handle_row_double_clicked((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (HistoryWidget::*)(const cpu_benchmark::core::benchmark::BenchmarkSessionResult & , const cpu_benchmark::core::system::SystemSummary & );
            if (_t _q_method = &HistoryWidget::view_result_requested; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
    }
}

const QMetaObject *cpu_benchmark::ui::history::HistoryWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *cpu_benchmark::ui::history::HistoryWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEhistorySCOPEHistoryWidgetENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int cpu_benchmark::ui::history::HistoryWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 3;
    }
    return _id;
}

// SIGNAL 0
void cpu_benchmark::ui::history::HistoryWidget::view_result_requested(const cpu_benchmark::core::benchmark::BenchmarkSessionResult & _t1, const cpu_benchmark::core::system::SystemSummary & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
QT_WARNING_POP
