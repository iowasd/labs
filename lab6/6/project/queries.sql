-- 1. Все бронирования с клиентами, столиками, залами и сотрудниками
SELECT r.reservation_id, c.full_name AS client, h.name AS hall,
       t.table_number, e.full_name AS employee, r.reservation_date,
       r.start_time, r.end_time, r.guests_count, r.status
FROM reservations r
JOIN clients c ON c.client_id = r.client_id
JOIN dining_tables t ON t.table_id = r.table_id
JOIN halls h ON h.hall_id = t.hall_id
JOIN employees e ON e.employee_id = r.employee_id
ORDER BY r.reservation_date, r.start_time, r.reservation_id;

-- 2. Бронирования на 21.12.2026
SELECT r.reservation_id, c.full_name, t.table_number,
       r.start_time, r.end_time, r.status
FROM reservations r
JOIN clients c ON c.client_id = r.client_id
JOIN dining_tables t ON t.table_id = r.table_id
WHERE r.reservation_date = '2026-12-21'
ORDER BY r.start_time;

-- 3. Столики вместимостью не менее четырёх человек
SELECT h.name AS hall, t.table_number, t.capacity
FROM dining_tables t
JOIN halls h ON h.hall_id = t.hall_id
WHERE t.capacity >= 4
ORDER BY t.capacity, t.table_number;

-- 4. Свободные столики 21.12.2026 с 12:30 до 13:30 (от двух мест)
SELECT h.name AS hall, t.table_number, t.capacity
FROM dining_tables t
JOIN halls h ON h.hall_id = t.hall_id
WHERE t.capacity >= 2 AND NOT EXISTS (
    SELECT 1 FROM reservations r
    WHERE r.table_id = t.table_id
      AND r.reservation_date = '2026-12-21'
      AND r.status = 'confirmed'
      AND r.start_time < '13:30' AND r.end_time > '12:30'
)
ORDER BY t.capacity, t.table_number;

-- 5. Количество бронирований каждого клиента
SELECT c.client_id, c.full_name, COUNT(r.reservation_id) AS bookings
FROM clients c
LEFT JOIN reservations r ON r.client_id = c.client_id
GROUP BY c.client_id, c.full_name
ORDER BY bookings DESC, c.full_name;

-- 6. Среднее число гостей в подтверждённых бронированиях
SELECT ROUND(AVG(guests_count)::numeric, 2) AS average_guests
FROM reservations
WHERE status = 'confirmed';

-- 7. Популярность столиков по числу подтверждённых бронирований
SELECT h.name AS hall, t.table_number,
       COUNT(r.reservation_id) AS confirmed_bookings
FROM dining_tables t
JOIN halls h ON h.hall_id = t.hall_id
LEFT JOIN reservations r ON r.table_id = t.table_id
                        AND r.status = 'confirmed'
GROUP BY h.name, t.table_number
ORDER BY confirmed_bookings DESC, h.name, t.table_number;

-- 8. Клиенты более чем с одним подтверждённым бронированием
SELECT c.full_name, COUNT(r.reservation_id) AS bookings
FROM clients c
JOIN reservations r ON r.client_id = c.client_id
WHERE r.status = 'confirmed'
GROUP BY c.client_id, c.full_name
HAVING COUNT(r.reservation_id) > 1
ORDER BY bookings DESC, c.full_name;

-- 9. Количество бронирований по залам
SELECT h.name AS hall, COUNT(r.reservation_id) AS bookings
FROM halls h
JOIN dining_tables t ON t.hall_id = h.hall_id
LEFT JOIN reservations r ON r.table_id = t.table_id
GROUP BY h.hall_id, h.name
ORDER BY h.name;

-- 10. Отменённые бронирования за 20–23.12.2026
SELECT r.reservation_id, c.full_name, r.reservation_date,
       r.start_time, r.status
FROM reservations r
JOIN clients c ON c.client_id = r.client_id
WHERE r.status = 'cancelled'
  AND r.reservation_date BETWEEN '2026-12-20' AND '2026-12-23'
ORDER BY r.reservation_date, r.start_time;
