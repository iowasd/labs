DROP TABLE IF EXISTS reservations CASCADE;
DROP TABLE IF EXISTS dining_tables CASCADE;
DROP TABLE IF EXISTS employees CASCADE;
DROP TABLE IF EXISTS clients CASCADE;
DROP TABLE IF EXISTS halls CASCADE;

CREATE TABLE halls (
    hall_id     SERIAL PRIMARY KEY,
    name        VARCHAR(100) NOT NULL UNIQUE,
    description VARCHAR(200)
);

CREATE TABLE clients (
    client_id   SERIAL PRIMARY KEY,
    full_name   VARCHAR(100) NOT NULL,
    phone       VARCHAR(20) NOT NULL UNIQUE
);

CREATE TABLE employees (
    employee_id SERIAL PRIMARY KEY,
    full_name   VARCHAR(100) NOT NULL,
    position    VARCHAR(100) NOT NULL
);

CREATE TABLE dining_tables (
    table_id     SERIAL PRIMARY KEY,
    table_number INTEGER NOT NULL CHECK (table_number > 0),
    capacity     INTEGER NOT NULL CHECK (capacity > 0),
    hall_id      INTEGER NOT NULL REFERENCES halls(hall_id)
                 ON UPDATE CASCADE ON DELETE RESTRICT,
    UNIQUE (hall_id, table_number)
);

CREATE TABLE reservations (
    reservation_id   SERIAL PRIMARY KEY,
    client_id        INTEGER NOT NULL REFERENCES clients(client_id)
                     ON UPDATE CASCADE ON DELETE RESTRICT,
    table_id         INTEGER NOT NULL REFERENCES dining_tables(table_id)
                     ON UPDATE CASCADE ON DELETE RESTRICT,
    employee_id      INTEGER NOT NULL REFERENCES employees(employee_id)
                     ON UPDATE CASCADE ON DELETE RESTRICT,
    reservation_date DATE NOT NULL,
    start_time       TIME NOT NULL,
    end_time         TIME NOT NULL,
    guests_count     INTEGER NOT NULL CHECK (guests_count > 0),
    status           VARCHAR(20) NOT NULL DEFAULT 'confirmed'
                     CHECK (status IN ('confirmed', 'cancelled', 'completed')),
    CHECK (end_time > start_time)
);

CREATE INDEX idx_reservations_date ON reservations(reservation_date);
CREATE INDEX idx_reservations_table_time
    ON reservations(table_id, reservation_date, start_time, end_time);
