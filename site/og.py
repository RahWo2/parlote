# Image d'aperçu quand on partage un lien : le haut de l'accueil, dans chaque langue
import os; from playwright.sync_api import sync_playwright
D=os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','docs'))
with sync_playwright() as p:
    b=p.chromium.launch()
    for l in ('en','fr','es','de'):
        g=b.new_page(viewport=dict(width=1200,height=630),locale='en-US',reduced_motion='reduce'); g.goto(f'file://{D}/'+('' if l=='en' else l+'/')+'index.html'); g.evaluate('document.fonts.ready')
        g.add_style_tag(content='nav.barre>a:not(.marque),.langue,.haut small,.suite{display:none!important}.haut{padding-block:6px 30px!important}')
        g.wait_for_timeout(200); g.screenshot(path=f'{D}/img/{l}/og.jpg',type='jpeg',quality=84); g.close()
