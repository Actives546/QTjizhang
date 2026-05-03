QT += widgets
TARGET = snake_game
TEMPLATE = app

HEADERS += \
    snake_types.h \
    difficulty_dialog.h \
    game_widget.h \
    main_window.h

SOURCES += \
    main.cpp \
    game_widget.cpp \
    main_window.cpp
