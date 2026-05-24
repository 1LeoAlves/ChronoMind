project(
    'ChronoMind',
    'c',
    version : '0.1.0'
)

gtk = dependency('gtk4')

cc = meson.get_compiler('c')

odbc = cc.find_library(
    'odbc32',
    required : true
)

inc = include_directories(
    'src/include'
)

sources = [
    'src/main.c',
    'src/database/connection.c',
    'src/ui/windows/login_view.c',
    'src/database/auth.c',
    'src/ui/windows/leaderboard_view.c',
    'src/ui/windows/main_window.c',
    'src/ui/windows/menu_view.c',
    'src/ui/windows/profile_view.c',
    'src/ui/windows/record_view.c'
]

executable(
    'chronomind',

    sources,

    include_directories : inc,

    dependencies : [
        gtk,
        odbc
    ],

    install : true
)