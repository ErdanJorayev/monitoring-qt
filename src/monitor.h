#pragma once

#include <cstdint>
#include <string>
#include <vector>

// Данные по одному смонтированному тому диска.
struct DiskInfo 
{
    std::string mountPoint;   // Точка монтирования, например "/" или "/home"
    std::string fileSystem;   // Тип файловой системы, например "ext4", "btrfs", "xfs"
    uint64_t totalBytes = 0;  // Общий размер тома в байтах
    uint64_t freeBytes  = 0;  // Свободный объём в байтах
};

// Данные ОЗУ
struct Ram_data
{
    uint64_t total;     
    uint64_t available;
};

// Снимок состояния системы за один цикл опроса
struct SystemSnapshot 
{
    double cpuPercent = 0.0;      // Загрузка CPU в процентах
    std::vector<DiskInfo> disks;  // Список отфильтрованных томов/дисков
};

// Главный класс для вычислений
class Monitor 
{
private:
    // Состояния предыдущего замера CPU для вычисления дельты
    uint64_t prevIdle  = 0;
    uint64_t prevTotal = 0;
    bool hasPrevCpu = false;
    
    double Cpu();
    Ram_data Ram();
    std::vector<DiskInfo> Disks() const;

public:
    Monitor() = default
    ~Monitor() = default;

    // Запрещение копирование и перемещение, чтобы данные 
    // были только из одного источника
    Monitor(const Monitor&) = delete;
    Monitor& operator=(const Monitor&) = delete;
    Monitor(Monitor&&) = delete;
    Monitor& operator=(Monitor&&) = delete;

    // Собирает снимок CPU, RAM и дисков за один вызов.
    SystemSnapshot sample();
};