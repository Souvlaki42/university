# ερωτημα 3
use personnel;

# ερωτημα 4
delimiter //
create trigger dept_update
before update on DEPT
for each row
begin
set new.DNAME = upper(new.DNAME);
end;
//
delimiter ;

update DEPT set DNAME="Operations" where DEPTNO=70;

select * from DEPT;

# ερωτημα 5
alter table DEPT add (no_of_employees INT);

describe DEPT;

# ερωτημα 6
update DEPT set no_of_employees = (select count(*) from EMP where EMP.DEPTNO = DEPT.DEPTNO);

select * from DEPT;

# ερωτημα 7
delimiter //
create trigger emp_insert
after insert on EMP
for each row
begin
update DEPT
set no_of_employees = ifnull(no_of_employees, 0) + 1
where DEPTNO = new.DEPTNO;
end;
//
delimiter ;

# ερωτημα 8
insert into EMP values(7985, "CLARKE", 200, 70, null);
select * from EMP;
select * from DEPT;

# ερωτημα 9
# 1. Ο trigger «αφυπνίζεται» λόγω της συνθήκης after insert on EMP
# 2. old.EMPNO<--null, old.NAME<--null, old.JOBNO<--null, old.DEPTNO<--null, old.COMM<--null
# 3. new.EMPNO<--7985, new.NAME<--’CLARKE’, new.JOBNO<--200, new.DEPTNO<--70, new.COMM<--null
# Άρα η δήλωση
# update DEPT
# set no_of_employees = ifnull(no_of_employees, 0) + 1
# where DEPTNO = new.DEPTNO;
# Είναι ισοδύναμη με τη δήλωση
# update DEPT
# set no_of_employees = ifnull(no_of_employees, 0) + 1
# where DEPTNO = 70;

# ερωτημα 10
delimiter //
create trigger emp_delete
after delete on EMP
for each row
begin
update DEPT
set no_of_employees = ifnull(no_of_employees - 1, 0)
where DEPTNO = old.DEPTNO;
end;
//
delimiter ;

delete from EMP where NAME = "CLARKE";
select * from EMP;
select * from DEPT;

# 1. Ο trigger «αφυπνίζεται» λόγω της συνθήκης after delete on EMP
# 2. old.EMPNO<--7985, old.NAME<--’CLARKE’, old.JOBNO<--200, old.DEPTNO<--70, old.COMM<--null
# 3. new.EMPNO<--null, new.NAME<--null, new.JOBNO<--null, new.DEPTNO<--null, new.COMM<--null
# Άρα η δήλωση
# update DEPT
# set no_of_employees = ifnull(no_of_employees - 1, 0)
# where DEPTNO = old.DEPTNO;
# Είναι ισοδύναμη με τη δήλωση
# update DEPT
# set no_of_employees = ifnull(no_of_employees - 1, 0)
# where DEPTNO = 70;

# ερωτημα 11
delimiter //
create trigger emp_update
after update on EMP
for each row
begin
update DEPT set no_of_employees = ifnull(no_of_employees - 1, 0) where DEPTNO = old.DEPTNO;
update DEPT set no_of_employees = ifnull(no_of_employees, 0) + 1 where DEPTNO = new.DEPTNO;
end;
//
delimiter ;

update EMP set DEPTNO = 60 where NAME = "NAVATHE";
select * from EMP;
select * from DEPT;

# 1. Ο trigger «αφυπνίζεται» λόγω της συνθήκης after update on EMP
# 2. old.EMPNO<--20, old.NAME<--’NAVATHE’, old.JOBNO<--200, old.DEPTNO<--50, old.COMM<--450
# 3. new.EMPNO<--20, new.NAME<--’NAVATHE’, new.JOBNO<--200, new.DEPTNO<--60, new.COMM<--450
# Άρα οι δηλώσεις
# update DEPT set no_of_employees = ifnull(no_of_employees - 1, 0) where DEPTNO = old.DEPTNO;
# update DEPT set no_of_employees = ifnull(no_of_employees, 0) + 1 where DEPTNO = new.DEPTNO;
# Είναι ισοδύναμες με τις δηλώσεις
# update DEPT set no_of_employees = ifnull(no_of_employees - 1, 0) where DEPTNO = 50;
# update DEPT set no_of_employees = ifnull(no_of_employees, 0) + 1 where DEPTNO = 60;

# ερωτημα 12
describe Information_schema.TRIGGERS;

select TRIGGER_NAME, EVENT_MANIPULATION, TRIGGER_SCHEMA
from INFORMATION_SCHEMA.TRIGGERS
where TRIGGER_SCHEMA = "personnel"
order by TRIGGER_NAME;

# ερωτημα 13
drop trigger dept_update;
drop trigger emp_delete;
drop trigger emp_insert;
drop trigger emp_update;

select TRIGGER_NAME, EVENT_MANIPULATION, TRIGGER_SCHEMA
from INFORMATION_SCHEMA.TRIGGERS
where TRIGGER_SCHEMA = "personnel"
order by TRIGGER_NAME;
