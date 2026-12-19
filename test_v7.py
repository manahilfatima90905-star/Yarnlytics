import subprocess,tempfile,shutil,pathlib,sys,json,urllib.request,urllib.error,sqlite3
root=pathlib.Path(__file__).resolve().parent
with tempfile.TemporaryDirectory() as d:
 db=pathlib.Path(d)/'test.db';shutil.copy(root/'YARNLYTICS.db',db)
 p=subprocess.Popen([str(pathlib.Path(sys.argv[1]).resolve()),str(db),'18767'],cwd=root,stdout=subprocess.PIPE,text=True)
 try:
  assert 'ready' in p.stdout.readline()
  def call(path,data={},bad=False):
   try:
    with urllib.request.urlopen(urllib.request.Request('http://127.0.0.1:18767/'+path,json.dumps(data).encode(),{'Content-Type':'application/json'}),timeout=5) as r: out=json.load(r)
   except urllib.error.HTTPError as e:
    assert bad;return json.load(e)
   assert not bad;return out
  a=dict(material='Cotton',thickness='DK',colour='Rose',grams=100,brand='Test',lot='A')
  i=call('stash/save',a)['id'];call('stash/use',dict(id=i,grams=100));assert not any(float(r[0])==i for r in call('stash/detail')['rows']);assert any(float(r[1])==i for r in call('stash/log')['rows']);print('PASS depleted stash removal and history')
  i=call('stash/save',a)['id'];call('stash/save',dict(a,id=i,grams=120));assert any(float(r[4])==120 for r in call('stash/detail')['rows'] if float(r[0])==i);call('stash/delete',dict(id=i));print('PASS stash edit and removal')
  s=dict(section='body',material='Cotton',thickness='DK',colour='Rose',area=1000,swatch_g=5,swatch_w=10,swatch_l=10,skein_g=100,skein_m=200,price=500)
  x=call('multi/estimate',dict(name='mixed',parts=[s,dict(s,material='Wool',colour='Gold',swatch_g=8)],margin=10));assert abs(x['buffered_g']-143)<1e-8 and x['skeins']==2;call('multi/estimate',dict(name='bad',parts=[dict(s,area=0)]),True);print('PASS mixed material estimation and invalid area')
  x=call('multi/reverse',dict(yarns=[a,dict(a,colour='Gold'),dict(a,material='Wool')]));assert x['projects'];assert all(sum(z['grams'] for z in r['allocation'])<=r['required_g']+1e-8 for r in x['projects']);print('PASS multi-yarn allocations')
  call('journal/save',dict(name='Test',notes='notes',rows_done=1,rows_target=5));assert call('journal')['rows'];print('PASS journal persistence')
  c=sqlite3.connect(db);assert c.execute('pragma integrity_check').fetchone()[0]=='ok';assert c.execute('select count(*) from crochet_projects').fetchone()[0]==100;print('PASS original reference count and integrity');c.close()
 finally:p.terminate();p.wait()
