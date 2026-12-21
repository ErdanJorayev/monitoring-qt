#include "monitor.h"
#include <charconv>
#include <cstdlib>
#include <fstream>
#include <string>


// Вычисление первых значений
Monitor::Monitor()
{
    Cpu();
}

double Monitor::Cpu()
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

void Ram(uint64_t & totalBytes, uint64_t & availBytes) const
{

}


/*
SystemSnapshot sample()
{
    SystemSnapshot snap;
    snap.cpuPercent = measureCpu();
    measureRam(snap.ramTotalBytes, snap.ramAvailBytes);
    snap.disks();
}
*/