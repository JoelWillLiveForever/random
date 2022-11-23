#pragma once

// Файлы export_shared.h и export_static.h генерируются CMake
// https://habr.com/ru/post/683204/
#ifndef RANDOM_STATIC_DEFINE
    #include <random/export_shared.h>
#else
    #include <random/export_static.h>
#endif