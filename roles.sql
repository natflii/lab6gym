
DO $$
BEGIN
    IF NOT EXISTS (SELECT 1 FROM pg_roles WHERE rolname = 'admin_role') THEN
        CREATE ROLE admin_role;
    END IF;

    IF NOT EXISTS (SELECT 1 FROM pg_roles WHERE rolname = 'guest_role') THEN
        CREATE ROLE guest_role;
    END IF;
END
$$;

GRANT CONNECT ON DATABASE gym_db2 TO admin_role, guest_role;
GRANT USAGE ON SCHEMA public TO admin_role, guest_role;

-- Права администратора
GRANT SELECT, INSERT, UPDATE, DELETE ON clients TO admin_role;
GRANT USAGE, SELECT ON SEQUENCE clients_id_seq TO admin_role;

GRANT EXECUTE ON PROCEDURE add_client(TEXT, TEXT, TEXT, INT, NUMERIC) TO admin_role;
GRANT EXECUTE ON PROCEDURE update_client(INT, TEXT, TEXT, TEXT, INT, NUMERIC) TO admin_role;
GRANT EXECUTE ON PROCEDURE delete_clients_by_trainer(TEXT) TO admin_role;
GRANT EXECUTE ON PROCEDURE clear_clients() TO admin_role;
GRANT EXECUTE ON PROCEDURE create_db_user(TEXT, TEXT, TEXT) TO admin_role;

GRANT EXECUTE ON FUNCTION get_all_clients() TO admin_role;
GRANT EXECUTE ON FUNCTION search_clients_by_trainer(TEXT) TO admin_role;

-- Права гостя
GRANT SELECT ON clients TO guest_role;
GRANT EXECUTE ON FUNCTION get_all_clients() TO guest_role;
GRANT EXECUTE ON FUNCTION search_clients_by_trainer(TEXT) TO guest_role;