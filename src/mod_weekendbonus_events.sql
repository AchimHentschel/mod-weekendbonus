-- Daily Bonus Monday-Thursday 18:00 - 22:00 (Duration 240 mins, Occurs every 1440 mins/24h)
INSERT INTO `game_event` (`eventEntry`, `start_time`, `end_time`, `occurence`, `length`, `description`, `announce`) 
VALUES (1000, '2024-01-01 18:00:00', '2030-01-01 00:00:00', 1440, 240, 'Daily Bonus 18-22h', 0) ON DUPLICATE KEY UPDATE `description` = VALUES(`description`);

-- Weekend Bonus Friday 22:00 - Sunday Night (Occurs every 10080 mins/weekly)
INSERT INTO `game_event` (`eventEntry`, `start_time`, `end_time`, `occurence`, `length`, `description`, `announce`) 
VALUES (1001, '2024-01-05 22:00:00', '2030-01-01 00:00:00', 10080, 3000, 'Weekend Bonus Fr-So', 0) ON DUPLICATE KEY UPDATE `description` = VALUES(`description`);