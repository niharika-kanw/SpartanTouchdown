cmake_minimum_required(VERSION 3.24)
project(GameLib)

set(SOURCE_FILES
        MainFrame.cpp
        MainFrame.h
        pch.h
        ids.h
        Item.cpp
        Item.h
        GameView.cpp
        GameView.h
        Game.cpp
        Game.h
        FootBall.cpp
        FootBall.h
        ItemBackground.cpp
        ItemBackground.h
        Visitor.cpp
        Visitor.h
        Platform.cpp
        Platform.h
        Coin.cpp
        Coin.h
        Timer.cpp
        Timer.h
        Sparty.cpp
        Sparty.h
        Score.cpp
        Score.h
        GoalPost.cpp
        GoalPost.h
        CollisionVisitor.cpp
        CollisionVisitor.h
        Enemy.cpp
        Enemy.h
        Level.cpp
        Level.h
        Bowser.cpp
        Bowser.h
        Fireball.cpp
        Fireball.h
        CoinVisitor.h
)

set(wxBUILD_PRECOMP OFF)
find_package(wxWidgets COMPONENTS core base media xrc html xml REQUIRED)

include(${wxWidgets_USE_FILE})

add_library(${PROJECT_NAME} STATIC ${SOURCE_FILES})

target_link_libraries(${PROJECT_NAME} ${wxWidgets_LIBRARIES})
