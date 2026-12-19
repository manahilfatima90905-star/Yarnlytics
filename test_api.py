import subprocess,tempfile,shutil,pathlib,sys,json,urllib.request,urllib.error,sqlite3
root=pathlib.Path(__file__).parent
with tempfile.TemporaryDirectory() as d:
 db=pathlib.Path(d)/'test.db';shutil.copy(root/'YARNLYTICS.db',db)
 p=subprocess.Popen([sys.argv[1],str(db),'18765'],stdout=subprocess.PIPE,text=True)
 try:
  assert 'ready' in p.stdout.readline()
  def call(path,data={},bad=False):
   try:
    with urllib.request.urlopen(urllib.request.Request('http://127.0.0.1:18765/'+path,json.dumps(data).encode(),{'Content-Type':'application/json'}),timeout=5) as r: out=json.load(r)
   except urllib.error.HTTPError as e:
    assert bad;return json.load(e)
   assert not bad;return out
  b=call('benchmark');print('Benchmark',b)
  s=dict(name='test',width=100,length=150,swatch_width=10,swatch_length=10,swatch_weight=5,skein_weight=100,skein_metres=200,price=500)
  x=call('swatch',s);assert x['base_g']==750 and x['skeins']==9 and x['cost']==4500
  x=call('swatch',dict(s,colours=[dict(colour='red',percent=50),dict(colour='blue',percent=50)]));assert x['skeins']==10
  call('swatch',dict(s,width=0),True);call('swatch',dict(s,colours=[dict(colour='red',percent=50)]),True)
  print('PASS swatch, colours, invalid inputs')
  t=dict(name='pattern',width=31,length=81,type='Table runner',material='Cotton',thickness='DK',stitch='Double crochet',hook=4,skein_weight=50,skein_metres=125)
  assert call('pattern',t)['base_g']>0;call('pattern',dict(t,craft='knitting'),True)
  call('reference/add',dict(t,craft='knitting',colour='Grey',grams=70,provenance='test fixture'));assert abs(call('pattern',dict(t,craft='knitting'))['base_g']-70)<1e-8
  print('PASS pattern, isolated knitting reference')
  x=call('reverse',dict(material='Cotton',thickness='DK',grams=100,skein_weight=50,price=500));assert x['projects'] and x['combination_leftover_g']>=0
  assert all(c['required_g']<=100 for c in x['combination']);assert not call('reverse',dict(material='none',thickness='DK',grams=100))['projects']
  i=call('stash/add',dict(material='Cotton',thickness='DK',colour='Grey',grams=100))['id'];assert call('reverse',dict(id=i))['projects'];call('stash/use',dict(id=i,grams=10));call('stash/use',dict(id=i,grams=100),True);call('stash/use',dict(id=i+.5,grams=1),True)
  print('PASS reverse, resizing, shopping, combination, stash')
  call('feedback',dict(id=1,actual_g=800));assert call('analytics')['rows'];assert call('history')['rows'];assert call('stash')['rows'];call('unknown',{},True)
  c=sqlite3.connect(db);assert c.execute('pragma integrity_check').fetchone()[0]=='ok';assert c.execute('select count(*) from crochet_projects').fetchone()[0]==100
  print('PASS feedback, history, analytics, integrity, unknown route')
 finally:
  p.terminate();p.wait()
  if "c" in locals(): c.close()
