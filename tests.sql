
-- Добавление клиентов
CALL add_client('Иван Петров', 'VIP', 'Кузнецов', 5, 5000);
CALL add_client('Анна Соколова', 'Базовый', 'Смирнов', 3, 2500);
CALL add_client('Дмитрий Иванов', 'Премиум', 'Смирнов', 4, 3500);

-- Показать всех
SELECT * FROM get_all_clients();

-- Поиск по тренеру
SELECT * FROM search_clients_by_trainer('Смирнов');

-- Обновление клиента
CALL update_client(1, 'Иван Петров', 'Премиум', 'Кузнецов', 6, 5500);

-- Проверка обновления
SELECT * FROM get_all_clients();

-- Удаление по тренеру
CALL delete_clients_by_trainer('Смирнов');

-- Проверка удаления
SELECT * FROM get_all_clients();

-- Очистка таблицы
CALL clear_clients();

-- Проверка очистки
SELECT * FROM get_all_clients();

SELECT routine_name, routine_type
FROM information_schema.routines
WHERE routine_schema = 'public';