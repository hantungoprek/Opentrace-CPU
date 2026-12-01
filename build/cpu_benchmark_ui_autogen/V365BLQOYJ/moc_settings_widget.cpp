/****************************************************************************
** Meta object code from reading C++ file 'settings_widget.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/ui/settings/settings_widget.hpp"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'settings_widget.hpp' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEsettingsSCOPESettingsWidgetENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEsettingsSCOPESettingsWidgetENDCLASS = QtMocHelpers::stringData(
    "cpu_benchmark::ui::settings::SettingsWidget",
    "theme_changed",
    "",
    "cpu_benchmark::ui::common::AppTheme",
    "theme",
    "default_worker_count_changed",
    "uint32_t",
    "workers",
    "default_stress_minutes_changed",
    "minutes",
    "history_retention_changed",
    "limit",
    "monitoring_settings_changed",
    "cpu_usage",
    "temperature"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEsettingsSCOPESettingsWidgetENDCLASS_t {
    uint offsetsAndSizes[30];
    char stringdata0[44];
    char stringdata1[14];
    char stringdata2[1];
    char stringdata3[36];
    char stringdata4[6];
    char stringdata5[29];
    char stringdata6[9];
    char stringdata7[8];
    char stringdata8[31];
    char stringdata9[8];
    char stringdata10[26];
    char stringdata11[6];
    char stringdata12[28];
    char stringdata13[10];
    char stringdata14[12];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEsettingsSCOPESettingsWidgetENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEsettingsSCOPESettingsWidgetENDCLASS_t qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEsettingsSCOPESettingsWidgetENDCLASS = {
    {
        QT_MOC_LITERAL(0, 43),  // "cpu_benchmark::ui::settings::..."
        QT_MOC_LITERAL(44, 13),  // "theme_changed"
        QT_MOC_LITERAL(58, 0),  // ""
        QT_MOC_LITERAL(59, 35),  // "cpu_benchmark::ui::common::Ap..."
        QT_MOC_LITERAL(95, 5),  // "theme"
        QT_MOC_LITERAL(101, 28),  // "default_worker_count_changed"
        QT_MOC_LITERAL(130, 8),  // "uint32_t"
        QT_MOC_LITERAL(139, 7),  // "workers"
        QT_MOC_LITERAL(147, 30),  // "default_stress_minutes_changed"
        QT_MOC_LITERAL(178, 7),  // "minutes"
        QT_MOC_LITERAL(186, 25),  // "history_retention_changed"
        QT_MOC_LITERAL(212, 5),  // "limit"
        QT_MOC_LITERAL(218, 27),  // "monitoring_settings_changed"
        QT_MOC_LITERAL(246, 9),  // "cpu_usage"
        QT_MOC_LITERAL(256, 11)   // "temperature"
    },
    "cpu_benchmark::ui::settings::SettingsWidget",
    "theme_changed",
    "",
    "cpu_benchmark::ui::common::AppTheme",
    "theme",
    "default_worker_count_changed",
    "uint32_t",
    "workers",
    "default_stress_minutes_changed",
    "minutes",
    "history_retention_changed",
    "limit",
    "monitoring_settings_changed",
    "cpu_usage",
    "temperature"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASScpu_benchmarkSCOPEuiSCOPEsettingsSCOPESettingsWidgetENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   44,    2, 0x06,    1 /* Public */,
       5,    1,   47,    2, 0x06,    3 /* Public */,
       8,    1,   50,    2, 0x06,    5 /* Public */,
      10,    1,   53,    2, 0x06,    7 /* Public */,
      12,    2,   56,    2, 0x06,    9 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, 0x80000000 | 6,    7,
    QMetaType::Void, QMetaType::Int,    9,
    QMetaType::Void, QMetaType::Int,   11,
    QMetaType::Void, QMetaType::Bool, QMetaType::Bool,   13,   14,

       0        // eod
};

Q_CONSTINIT const QMetaObject cpu_benchmark::ui::settings::SettingsWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEsettingsSCOPESettingsWidgetENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASScpu_benchmarkSCOPEuiSCOPEsettingsSCOPESettingsWidgetENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEsettingsSCOPESettingsWidgetENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<SettingsWidget, std::true_type>,
        // method 'theme_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<cpu_benchmark::ui::common::AppTheme, std::false_type>,
        // method 'default_worker_count_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<uint32_t, std::false_type>,
        // method 'default_stress_minutes_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'history_retention_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'monitoring_settings_changed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>
    >,
    nullptr
} };

void cpu_benchmark::ui::settings::SettingsWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<SettingsWidget *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->theme_changed((*reinterpret_cast< std::add_pointer_t<cpu_benchmark::ui::common::AppTheme>>(_a[1]))); break;
        case 1: _t->default_worker_count_changed((*reinterpret_cast< std::add_pointer_t<uint32_t>>(_a[1]))); break;
        case 2: _t->default_stress_minutes_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 3: _t->history_retention_changed((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 4: _t->monitoring_settings_changed((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[2]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (SettingsWidget::*)(cpu_benchmark::ui::common::AppTheme );
            if (_t _q_method = &SettingsWidget::theme_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (SettingsWidget::*)(uint32_t );
            if (_t _q_method = &SettingsWidget::default_worker_count_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (SettingsWidget::*)(int );
            if (_t _q_method = &SettingsWidget::default_stress_minutes_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (SettingsWidget::*)(int );
            if (_t _q_method = &SettingsWidget::history_retention_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (SettingsWidget::*)(bool , bool );
            if (_t _q_method = &SettingsWidget::monitoring_settings_changed; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
    }
}

const QMetaObject *cpu_benchmark::ui::settings::SettingsWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *cpu_benchmark::ui::settings::SettingsWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASScpu_benchmarkSCOPEuiSCOPEsettingsSCOPESettingsWidgetENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int cpu_benchmark::ui::settings::SettingsWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 5;
    }
    return _id;
}

// SIGNAL 0
void cpu_benchmark::ui::settings::SettingsWidget::theme_changed(cpu_benchmark::ui::common::AppTheme _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void cpu_benchmark::ui::settings::SettingsWidget::default_worker_count_changed(uint32_t _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void cpu_benchmark::ui::settings::SettingsWidget::default_stress_minutes_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void cpu_benchmark::ui::settings::SettingsWidget::history_retention_changed(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void cpu_benchmark::ui::settings::SettingsWidget::monitoring_settings_changed(bool _t1, bool _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
QT_WARNING_POP
