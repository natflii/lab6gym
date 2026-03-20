
-- Добавление клиента
CREATE OR REPLACE PROCEDURE add_client(
    p_name TEXT,
    p_membership TEXT,
    p_trainer TEXT,
    p_visits INT,
    p_fee NUMERIC
)
LANGUAGE plpgsql
AS $$
BEGIN
    INSERT INTO clients(full_name, membership_type, trainer_name, visits_per_week, monthly_fee)
    VALUES (p_name, p_membership, p_trainer, p_visits, p_fee);
END;
$$;


-- Получить всех клиентов
CREATE OR REPLACE FUNCTION get_all_clients()
RETURNS TABLE(
    id INT,
    full_name TEXT,
    membership_type TEXT,
    trainer_name TEXT,
    visits_per_week INT,
    monthly_fee NUMERIC
)
LANGUAGE plpgsql
AS $$
BEGIN
    RETURN QUERY
    SELECT
        c.id,
        c.full_name,
        c.membership_type,
        c.trainer_name,
        c.visits_per_week,
        c.monthly_fee
    FROM clients c
    ORDER BY c.id;
END;
$$;


-- Поиск по тренеру
CREATE OR REPLACE FUNCTION search_clients_by_trainer(p_trainer TEXT)
RETURNS TABLE(
    id INT,
    full_name TEXT,
    membership_type TEXT,
    trainer_name TEXT,
    visits_per_week INT,
    monthly_fee NUMERIC
)
LANGUAGE plpgsql
AS $$
BEGIN
    RETURN QUERY
    SELECT
        c.id,
        c.full_name,
        c.membership_type,
        c.trainer_name,
        c.visits_per_week,
        c.monthly_fee
    FROM clients c
    WHERE c.trainer_name = p_trainer
    ORDER BY c.id;
END;
$$;


-- Обновление клиента
CREATE OR REPLACE PROCEDURE update_client(
    p_id INT,
    p_name TEXT,
    p_membership TEXT,
    p_trainer TEXT,
    p_visits INT,
    p_fee NUMERIC
)
LANGUAGE plpgsql
AS $$
BEGIN
    UPDATE clients
    SET
        full_name = p_name,
        membership_type = p_membership,
        trainer_name = p_trainer,
        visits_per_week = p_visits,
        monthly_fee = p_fee
    WHERE id = p_id;
END;
$$;


-- Удаление по тренеру
CREATE OR REPLACE PROCEDURE delete_clients_by_trainer(p_trainer TEXT)
LANGUAGE plpgsql
AS $$
BEGIN
    DELETE FROM clients
    WHERE trainer_name = p_trainer;
END;
$$;


-- Очистка таблицы
CREATE OR REPLACE PROCEDURE clear_clients()
LANGUAGE plpgsql
AS $$
BEGIN
    DELETE FROM clients;
END;
$$;


-- Создание пользователя
CREATE OR REPLACE PROCEDURE create_db_user(
    username TEXT,
    userpassword TEXT,
    rolename TEXT
)
LANGUAGE plpgsql
AS $$
BEGIN
    EXECUTE format('CREATE USER %I WITH PASSWORD %L', username, userpassword);
    EXECUTE format('GRANT %I TO %I', rolename, username);
END;
$$;
