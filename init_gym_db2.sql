
CREATE DATABASE gym_db2;

\c gym_db2;

CREATE TABLE clients (
    id SERIAL PRIMARY KEY,
    full_name TEXT NOT NULL,
    membership_type TEXT,
    trainer_name TEXT,
    visits_per_week INT,
    monthly_fee NUMERIC
);