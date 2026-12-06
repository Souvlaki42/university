# ερωτημα 3
use personnel;

# ερωτημα 4
create view EMP_VIEW(e_ID, e_Name, e_Job, e_Dept, e_Comm)
as select EMPNO, NAME, JOBNO, DEPTNO, COMM from EMP;

# ερωτημα 5
select * from EMP_VIEW;

# ερωτμα 6
insert into EMP(EMPNO, NAME, JOBNO, DEPTNO, COMM) values (90, 'CLARKE', 100, 50, NULL);

select * from EMP;
select * from EMP_VIEW;

# ερωτημα 7
insert into EMP_VIEW(e_ID, e_Name, e_Job, e_Dept, e_Comm)
values (100, 'adams', 100, 60, null);
update EMP_VIEW set e_Job=200 where e_ID=100;

select * from EMP;
select * from EMP_VIEW;

# ερωτημα 8
create view EMP_ON_SALES(e_ID, e_Name, e_Job, e_Dept, e_Comm) as
select EMPNO, NAME, JOBNO, DEPTNO, COMM from EMP
where DEPTNO in (select DEPTNO from DEPT where DNAME='SALES');

select * from EMP;
select * from EMP_ON_SALES;

# ερωτημα 9
insert into EMP(EMPNO, NAME, JOBNO, DEPTNO, COMM) values (110, 'NAVATHE', 100, 60, NULL);

# ερωτημα 10
# Το στοιχείο του βήματος 9 εμφανίζεται στο πίνακα EMP επειδή ο πίνακας αυτός είναι ένας απλός MYSQL πίνακας και οι στήλες του διαφέρουν από της στήλες του προηγούμενου εργαζόμενου με όνομα NAVATHE.

# ερωτημα 11
# Το στοιχείο του βήματος 9 δεν εμφανίζεται στην όψη EMP_ON_SALES επειδή έχει DEPTNO 60 και άρα ανοίκει στο τμήμα ACCOUNTING και όχι στο τμήμα SALES.
# Διαφορετικά θα εμφανίζονταν επείδη η όψη πάντα δέχεται αλλαγές από τον αναφερόμενο πίνακα.

# ερωτημα 12
insert into EMP_ON_SALES(e_ID, e_Name, e_Job, e_Dept, e_Comm)
values (120, 'ELMASRI', 100, 60, NULL);

# ερωτημα 13
# Το στοιχείο του βήματος 12 εμφανίζεται στο πίνακα EMP επειδή η όψη EMP_ON_SALES δεν παραβιάζει του κανόνες και άρα είναι ενημερώσιμη, οπότε αλλαγές σε αυτήν εμφανίζονται και στον πίνακα EMP.

# ερωτημα 14
# Το στοιχείο του βήματος 12 δεν εμφανίζεται στην όψη EMP_ON_SALES επειδή έχει DEPTNO 60 και άρα ανοίκει στο τμήμα ACCOUNTING και όχι στο τμήμα SALES.
# Διαφορετικά θα εμφανίζονταν.

# ερωτημα 15
create view EMP_ON_SALES_S(e_ID, e_Name, e_Job, e_Dept, e_Comm)
as select EMPNO, NAME, JOBNO, DEPTNO, COMM from EMP
where DEPTNO in(select DEPTNO from DEPT where DNAME='SALES') with check option;

# ερωτημα 16
insert into EMP_ON_SALES_S(e_ID, e_Name, e_Job, e_Dept, e_Comm)
values (130, 'DATE', 100, 50, NULL);

select * from EMP;
select * from EMP_ON_SALES_S;

# ερωτημα 17
# Το στοιχείο του βήματος 16 απέτυχε να εισαχθεί επειδή έχει DEPTNO 60 και άρα ανοίκει στο τμήμα ACCOUNTING και όχι στο τμήμα SALES.
# Άρα δεν πλήρει τις προυποθέσεις τις φυλασσόμενης όψης EMP_ON_SALES_S. Διαφορετικά θα εμφανίζονταν επείδη η όψη δεν παραβιάζει τους
# κανόνες και άρα είναι ενημερώσιμη, οπότε αλλαγές σε αυτήν εμφανίζονται και στον πίνακα EMP.

# ερωτημα 18
# Το στοιχείο του βήματος 16 απέτυχε να εισαχθεί επειδή έχει DEPTNO 60 και άρα ανοίκει στο τμήμα ACCOUNTING και όχι στο τμήμα SALES.
# Άρα δεν πλήρει τις προυποθέσεις τις φυλασσόμενης όψης EMP_ON_SALES_S. Διαφορετικά θα εμφανίζονταν.

# ερωτημα 19
create view EMP_DISTINCT_NAMES (NAME) as select distinct NAME from EMP order by NAME;

# ερωτημα 20
insert into EMP_DISTINCT_NAMES values ('GREEN');
# Η όψη EMP_DISTINCT_NAMES είναι μη ενημερώσιμη γιατί περιέχη τους όρους dinstict και order by. Με αποτέλεσμα η εισαγωγή να αποτύχει.

# ερώτημα 21
drop view if exists GROUP_EMP;
drop view if exists EMP_DEPT_VIEW;
drop view if exists new_EMP_DEPT_VIEW;

create view GROUP_EMP(DEPT, COUNT_EMP, AVG_COMM) as select DEPTNO, count(*), avg(COMM) from
EMP group by DEPTNO;

select * from GROUP_EMP;

create view EMP_DEPT_VIEW(EMPNO, NAME, JOBNO, DEPTNO, DNAME)
as select EMPNO, NAME, JOBNO, EMP.DEPTNO, DNAME
from EMP inner join DEPT on EMP.DEPTNO=DEPT.DEPTNO;

select * from EMP_DEPT_VIEW;

create view new_EMP_DEPT_VIEW(EMPNO, NAME, JOBNO, DEPTNO)
as select EMPNO, NAME, JOBNO, EMP.DEPTNO
from EMP inner join DEPT on EMP.DEPTNO=DEPT.DEPTNO;

select * from new_EMP_DEPT_VIEW;

# Η όψη GROUP_EMP είναι μη ενημερώσιμη γιατί περιεχει τις συναρτήσεις count και avg, και εμπεριέχει το πλήθος των υπαλλήλων και την μέση προμήθεια άνα τμήμα.
# Η όψη EMP_DEPT_VIEW είναι ενημερώσιμη και εμπεριέχει για κάθε υπάλληλο, τον αριθμό, το όνομα, τον αριθμό της δουλείας, το τμήμα και τον αριμό του τμήματος του/της.
# Η όψη new_EMP_DEPT_VIEW είναι ενημερώσιμη και εμπεριέχει για κάθε υπάλληλο, τον αριθμό, το όνομα, τον αριθμό της δουλείας και τον αριμό του τμήματος του/της.

# ερωτημα 21
select TABLE_NAME, IS_UPDATABLE, CHECK_OPTION
FROM INFORMATION_SCHEMA.VIEWS where TABLE_SCHEMA = DATABASE()
and (TABLE_NAME = "GROUP_EMP" or TABLE_NAME = "EMP_DEPT_VIEW" or TABLE_NAME = "new_EMP_DEPT_VIEW");
