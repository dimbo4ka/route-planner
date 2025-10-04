# 🚆 Route Planner

Консольное приложение на C++ для поиска маршрутов между любыми двумя городами 
с использованием [Yandex.Rasp API](https://yandex.ru/dev/rasp/).  
Поддерживает маршруты с одной пересадкой, кэширование запросов в памяти.

---

## ⚡ Возможности
- Поиск маршрутов **между любыми городами** на указанную дату.
- Поддержка до **1 пересадки**.
- **Кэширование** — для уменьшения количества запросов к API.
- Обработка ошибок при работе с сетью и API.
- Использование внешних библиотек:
  - [`C++ Requests`](https://github.com/libcpr/cpr) — HTTP-запросы.
  - [`nlohmann/json`](https://github.com/nlohmann/json) — парсинг JSON.
  - [`arg-parser`](https://github.com/dimbo4ka/arg-parser) — парсинг аргументов комадной строки.

---

## 📦 Установка
```bash
git clone https://github.com/dimbo4ka/route-planner.git
cd route-planner
cmake -S . -B build
cd build
```
