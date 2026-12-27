#include "monitor.h"
#include <charconv>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <string>
#include <iostream>
#include <sys/statvfs.h>

Monitor::Monitor()
{
    Cpu(); // Вычисление первых значений CPU
}

uint64_t Monitor::Cpu()
{
    // Открываем файл
    std::ifstream in("/proc/stat");
    if(!in)
    {
        std::cerr << "Не удалось открыть /proc/stat!\n"
                  << "Проверьте файл\n";
        return 0.0;
    }

    std::string str;       // Строка для чтение файла

    uint64_t nowIdle = 0;  // Время простаивание
    uint64_t nowTotal = 0; // Суммарное время
    uint64_t temp = 0;     // Временная переменная

    in >> str;             // Пропуск слово "cpu"

    for (int i = 0; in >> str && i < 8; ++i)
    {
        const auto [ptr, ec] = std::from_chars(str.data(), str.data() + str.size(), temp); // Переводим строки в числа
        
        // Проверка парсинга
        if (ec != std::errc{})
            return 0.0;    

        nowTotal += temp;    // Складываем все значения

        if (i > 2 && i < 5) 
            nowIdle += temp; // Складываем для замера простаивание
    }
    in.close();
 
    // Вычисление начальных значений
    if (!hasPrevCpu)
    {
        hasPrevCpu = true;
        prevIdle = nowIdle;
        prevTotal = nowTotal;
        return 0.0;
    }
    // Вычисление загруженности cpu через дельты
    const uint64_t delta_idle = nowIdle - prevIdle;
    const uint64_t delta_total = nowTotal - prevTotal;
    const uint64_t busy = delta_total - delta_idle;
    const double cpu_proc = static_cast<double>(busy) / delta_total * 100.0;

    prevIdle = nowIdle;
    prevTotal = nowTotal;

    return cpu_proc; 
}

Ram_data Monitor::Ram() 
{
    // Открываем файл
    std::ifstream in("/proc/meminfo");
    if(!in)
    {
        std::cerr << "Не удалось открыть /proc/meminfo!\n"
                  << "Проверьте файл\n";
        exit(EXIT_FAILURE);
    }

    Ram_data mem{0, 0};

    std::string MemTot, MemAvlbe, str;

    bool totflag = false;
    bool avflag = false;

    while (in >> str && (!totflag || !avflag)) 
    {
        if (str == "MemTotal:")
        {
            in >> MemTot;
            in >> str;
            totflag = true;
        }
        if (str == "MemAvailable:")
        {
            in >> MemAvlbe;
            in >> str;
            avflag = true;
        }
    }

    in.close();

    const auto[ptr1, ec1] = std::from_chars(MemTot.data(), MemTot.data() 
                  + MemTot.size(), mem.total);
    if (ec1 != std::errc{}) 
        mem.total = 0;

    const auto[ptr2, ec2] = std::from_chars(MemAvlbe.data(), MemAvlbe.data() 
                  + MemAvlbe.size(), mem.available);
    if (ec2 != std::errc{}) 
        mem.available = 0;
    

    mem.total *= 1024;
    mem.available *= 1024;
    
    return mem;
}

std::vector<DiskInfo> Monitor::Disks() const
{
    // Открытие файла
    std::ifstream in("/proc/self/mounts");
    if(!in)
    {
        std::cerr << "Не удалось открыть /proc/self/mounts!\n"
                  << "Проверьте файл\n";
        return {};
    }

    std::vector<DiskInfo> disks;         // Разделы накопителя
    std::string source, mount, fs, opts; // Для парсинга
    int dump = 0, pass = 0;

    while(in >> source >> mount >> fs >> opts >> dump >> pass)
    {
        // Поиск реального накопителя
        if(source.rfind("/dev/", 0) != 0)
            continue;

        // Фильтр по файловой системе
        if(fs == "squashfs" || fs == "tmpfs" || fs == "overlay")
            continue;

        // Создание структуры для размера разделов
        struct statvfs st{};                  // Создание структуры для размера разделов
        if(statvfs(mount.c_str(), &st) != 0)  // Вызов syscall linux 
            continue;

        // f_frsize размер одного блока    
        const uint64_t blockSz = st.f_frsize;
        if(blockSz == 0 || st.f_blocks == 0)
            continue;

        
        DiskInfo ds;
        ds.mountPoint = mount;
        ds.fileSystem = fs;
        ds.totalBytes = static_cast<uint64_t>(st.f_blocks) * blockSz;
        ds.freeBytes  = static_cast<uint64_t>(st.f_bavail) * blockSz;

        disks.push_back(ds);
    }

    in.close();
    return disks;
}


SystemSnapshot Monitor::sample()
{
    SystemSnapshot snap;
    snap.cpuPercent = Cpu();
    snap.ramPercent = Ram();
    snap.disks      = Disks();

    return snap;
}
