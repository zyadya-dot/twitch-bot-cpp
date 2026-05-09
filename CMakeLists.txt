cmake_minimum_required(VERSION 3.22)
project(TwitchBotControlCenter VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6
find_package(Qt6 COMPONENTS 
    Core 
    Gui 
    Widgets 
    Network 
    Sql 
    Concurrent
    REQUIRED
)

# Find external libraries
find_package(CURL REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SQLITE3 REQUIRED sqlite3)

# Source files
set(SOURCES
    src/main.cpp
    src/gui/MainWindow.cpp
    src/gui/tabs/MusicTab.cpp
    src/gui/tabs/ChatTab.cpp
    src/gui/tabs/TTSTab.cpp
    src/gui/tabs/QuizTab.cpp
    
    src/modules/music/MusicManager.cpp
    src/modules/chat/ChatManager.cpp
    src/modules/tts/TTSManager.cpp
    src/modules/quiz/QuizEngine.cpp
    
    src/api/APIClient.cpp
    src/api/YouTubeAPI.cpp
    src/api/SevenTVAPI.cpp
    
    src/data/Database.cpp
    
    src/gui/integration/MusicIntegration.cpp
    
    src/utils/Logger.cpp
    src/utils/Config.cpp
    src/utils/Helpers.cpp
)

# Header files
set(HEADERS
    include/gui/MainWindow.h
    include/gui/tabs/MusicTab.h
    include/gui/tabs/ChatTab.h
    include/gui/tabs/TTSTab.h
    include/gui/tabs/QuizTab.h
    
    include/modules/music/MusicManager.h
    include/modules/chat/ChatManager.h
    include/modules/tts/TTSManager.h
    include/modules/quiz/QuizEngine.h
    
    include/api/APIClient.h
    include/api/YouTubeAPI.h
    include/api/SevenTVAPI.h
    
    include/data/Database.h
    include/data/Models.h
    
    include/gui/integration/MusicIntegration.h
    
    include/utils/Logger.h
    include/utils/Config.h
    include/utils/Helpers.h
)

# Create executable
add_executable(twitch-bot-cpp ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(twitch-bot-cpp
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
    Qt6::Sql
    Qt6::Concurrent
    CURL::libcurl
    nlohmann_json::nlohmann_json
    ${SQLITE3_LIBRARIES}
    uuid
)

target_include_directories(twitch-bot-cpp PRIVATE ${SQLITE3_INCLUDE_DIRS})

# Include directories
target_include_directories(twitch-bot-cpp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Enable testing
# enable_testing()
# add_subdirectory(tests)
