-- get  the 3 highest  scoring students.
-- first SCORE desc.
-- then ID asc

SELECT ID, NAME
FROM STUDENT
ORDER BY SCORE DESC, ID ASC
LIMIT 3;
