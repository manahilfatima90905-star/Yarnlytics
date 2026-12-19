import pathlib, tempfile, shutil, subprocess, sys, urllib.request
from playwright.sync_api import sync_playwright
root=pathlib.Path(__file__).resolve().parent
exe=str(pathlib.Path(sys.argv[1]).resolve())
with tempfile.TemporaryDirectory() as d:
 db=pathlib.Path(d)/'test.db';shutil.copy(root/'YARNLYTICS.db',db)
 p=subprocess.Popen([exe,str(db),'18766'],cwd=root,stdout=subprocess.PIPE,text=True)
 try:
  assert 'ready' in p.stdout.readline()
  with sync_playwright() as w:
   browser=w.chromium.launch(executable_path=shutil.which('chromium') or None,args=['--no-sandbox','--disable-dev-shm-usage','--disable-gpu'])
   page=browser.new_page(reduced_motion='no-preference'); errors=[];page.on('pageerror',lambda e:errors.append(str(e)))
   page.goto('http://127.0.0.1:18766/?utm_source=test');page.locator('.hero').wait_for();assert page.evaluate('document.getAnimations().length')>=3
   page.mouse.move(200,200);page.wait_for_timeout(100);assert page.locator('.motion-cursor').is_visible();assert page.locator('canvas.motion-cursor').is_visible()
   for route in ['swatch','pattern','reverse','stash','history','analytics','reference']:
    page.locator(f'nav a[href="#{route}"]').click();page.locator('#result').wait_for()
    if route in ['swatch','pattern','reverse']:
     page.locator('#f button').click();page.locator('.bloom').wait_for();assert not page.locator('.error').count()
   page.set_viewport_size({'width':375,'height':800});page.locator('nav a[href="#home"]').click();assert page.evaluate('document.documentElement.scrollWidth <= innerWidth')
   assert not errors,errors
   assert urllib.request.urlopen('http://127.0.0.1:18766/favicon.ico').status==200
   browser.close();print('PASS browser routing, homepage motion, cursor thread, three calculators, navigation, mobile homepage, favicon, no JS errors')
 finally:p.terminate();p.wait()
