import sqlite3, subprocess, tempfile, shutil, pathlib, sys
root=pathlib.Path(__file__).resolve().parent
exe=pathlib.Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory() as d:
 db=pathlib.Path(d)/'test.db';shutil.copy(root/'YARNLYTICS.db',db)
 def run(s):
  p=subprocess.run([str(exe),str(db)],input=s,text=True,capture_output=True,timeout=10);assert p.returncode==0,p.stderr;return p.stdout+p.stderr
 c=sqlite3.connect(db);original=c.execute('select * from crochet_projects').fetchall()
 out=run('1\nmetric\nrectangle\n100\n150\nTest\n10\n10\n5\n1\n10\n100\n200\n500\n0\n');assert 'Base g: 750.00; buffered g: 825.00; metres: 1650.00; skeins: 9.00; cost: 4500.00' in out
 eid=c.execute('select max(id) from estimates').fetchone()[0];print('PASS swatch and history insertion')
 assert 'Test' in run('4\n0\n');print('PASS history display')
 out=run('2\nmetric\nrectangle\n31\n81\nPattern\nTable runner\ncotton\ndk\ndouble crochet\n4\n10\n50\n125\n500\n0\n');assert 'Base g:' in out and 'Reference spread' in out;print('PASS pattern case normalization')
 out=run('3\ncotton\nDK\n\n100\n10\n0\n');assert '75.57 g | FEASIBLE' in out and 'NEEDS MORE' in out;print('PASS reverse ranking and margin')
 out=run('3\nnonexistent\nDK\n\n100\n10\n0\n');assert 'No matching references' in out;print('PASS reverse no matches')
 run(f'5\n{eid}\n800\nyes\nBlanket\nCotton\nDK\nDouble crochet\nGrey\n4\n100\n150\nrectangle\n0\n');assert c.execute('select count(*) from learned_projects where estimate_id=?',(eid,)).fetchone()[0]==1
 run(f'5\n{eid}\n800\nno\n0\n');assert c.execute('select count(*) from learned_projects where estimate_id=?',(eid,)).fetchone()[0]==0;print('PASS feedback insert and withdrawal')
 out=run('6\n\nCotton\nDK\nGrey\n1e100\n100\n0\n');assert 'Invalid number' in out and 'nonempty' in out
 sid=c.execute('select max(id) from stash').fetchone()[0];assert 'Grey' in run('7\n0\n');print('PASS stash add/view and invalid inputs')
 out=run(f'8\n{sid}.5\n{sid}\n0.000001\n0\n');assert 'positive integer' in out and 'Stock deducted' in out;assert abs(c.execute('select grams from stash where id=?',(sid,)).fetchone()[0]-99.999999)<1e-10
 assert 'insufficient stock' in run(f'8\n{sid}\n101\n0\n');print('PASS stash precision, integer IDs and overdraft')
 assert original==c.execute('select * from crochet_projects').fetchall();assert c.execute('pragma integrity_check').fetchone()[0]=='ok';print('PASS original data preservation and integrity')
 c.close()
