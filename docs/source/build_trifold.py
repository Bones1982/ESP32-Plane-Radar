from pathlib import Path
from reportlab.pdfgen import canvas
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.platypus import Paragraph,Table,TableStyle,Spacer,Frame,KeepTogether
from reportlab.lib.styles import ParagraphStyle
from reportlab.lib import colors
from pypdf import PdfReader,PdfWriter
from pypdf.generic import NameObject,DictionaryObject,BooleanObject
from math import sin,cos,pi
import reportlab
FONTDIR=Path(reportlab.__file__).parent/'fonts'
pdfmetrics.registerFont(TTFont('Guide',str(FONTDIR/'Vera.ttf')))
pdfmetrics.registerFont(TTFont('GuideBold',str(FONTDIR/'VeraBd.ttf')))
pdfmetrics.registerFontFamily('Guide',normal='Guide',bold='GuideBold',italic='Guide',boldItalic='GuideBold')
import argparse
parser=argparse.ArgumentParser();parser.add_argument('--output',default='Airline-Radar-Trifold.pdf');args=parser.parse_args()
OUT=Path(args.output);OUT.parent.mkdir(parents=True,exist_ok=True)
NAVY=colors.HexColor('#10263D');TEAL=colors.HexColor('#137C88');INK=colors.HexColor('#22384B');MUTED=colors.HexColor('#52687B');PALE=colors.HexColor('#F0F5F8');LINE=colors.HexColor('#CBD8E1');BLUE=colors.HexColor('#087DCD');GOLD=colors.HexColor('#B47700');WHITE=colors.white
styles={
 'title':ParagraphStyle('title',fontName='GuideBold',fontSize=18,leading=20,textColor=NAVY,spaceAfter=9),
 'deck':ParagraphStyle('deck',fontName='Guide',fontSize=8.6,leading=11.2,textColor=MUTED,spaceAfter=9),
 'body':ParagraphStyle('body',fontName='Guide',fontSize=8.5,leading=10.9,textColor=INK,spaceAfter=6),
 'section':ParagraphStyle('section',fontName='GuideBold',fontSize=10,leading=12,textColor=TEAL,spaceBefore=7,spaceAfter=4),
 'q':ParagraphStyle('q',fontName='GuideBold',fontSize=8.5,leading=10.8,textColor=NAVY,spaceBefore=7,spaceAfter=3),
 'small':ParagraphStyle('small',fontName='Guide',fontSize=7.4,leading=9.2,textColor=MUTED,spaceAfter=4),
 'cell':ParagraphStyle('cell',fontName='Guide',fontSize=8,leading=10.3,textColor=INK),
 'head':ParagraphStyle('head',fontName='GuideBold',fontSize=8,leading=10.3,textColor=WHITE),
}
def P(t,kind='body'):return Paragraph(t,styles[kind])
def H(t):return P(t,'section')
def Q(q,a):return [P(q,'q'),P(a)]
def T(headers,rows,widths):
 t=Table([[P(x,'head') for x in headers]]+[[P(x,'cell') for x in row] for row in rows],colWidths=widths,hAlign='LEFT')
 t.setStyle(TableStyle([('BACKGROUND',(0,0),(-1,0),NAVY),('ROWBACKGROUNDS',(0,1),(-1,-1),[WHITE,PALE]),('VALIGN',(0,0),(-1,-1),'TOP'),('LEFTPADDING',(0,0),(-1,-1),5),('RIGHTPADDING',(0,0),(-1,-1),5),('TOPPADDING',(0,0),(-1,-1),5),('BOTTOMPADDING',(0,0),(-1,-1),5)]));return t

def panel(c,x,w,content,name):
 items=[item for block in content for item in (block if isinstance(block,list) else [block])];frame=Frame(x+20,20,w-40,572,leftPadding=0,rightPadding=0,topPadding=0,bottomPadding=0)
 frame.addFromList(items,c)
 if items:raise RuntimeError(f'{name} overflow: '+str(len(items))+' remaining flowables')
def folds(c,positions):
 c.saveState();c.setStrokeColor(LINE);c.setLineWidth(.45);c.setDash(2,4)
 for x in positions:c.line(x,12,x,600)
 c.restoreState()

from reportlab.graphics.barcode.qr import QrCodeWidget
from reportlab.graphics.shapes import Drawing
REPO='https://github.com/Bones1982/ESP32-Plane-Radar'
def qr():
 widget=QrCodeWidget(REPO);b=widget.getBounds();size=86
 d=Drawing(size,size,transform=[size/(b[2]-b[0]),0,0,size/(b[3]-b[1]),0,0]);d.add(widget);return d
faq=[P('Quick fixes','title'),P('Check these first if setup, Wi-Fi or the display is not behaving as expected.','deck'),
 Q('No PlaneRadar-Setup network?','A configured unit reconnects directly. To change Wi-Fi or airline, hold BOOT about <b>10 seconds</b>. Configure one unit at a time.'),
 Q('Phone says "No internet"?','That is normal on the temporary setup network. Stay connected and open <b>http://192.168.4.1</b>. Use http, not https.'),
 Q('Setup page will not open?','Rejoin PlaneRadar-Setup and try another browser. Temporarily pause a VPN or automatic mobile-data switching if it interferes; restore it afterward.'),
 Q('Wi-Fi connection fails?','Check the password, move nearer the router and use <b>2.4 GHz</b>. A combined-band router must allow 2.4 GHz clients. Networks requiring browser sign-in are not suitable.'),
 Q('No aircraft?','Watch the update age and allow fresh reports. Check the selected airline and airport. Only <b>mainline callsigns</b> qualify; regional codeshares are not inferred. Ground reports and aircraft outside <b>1,000-30,000 ft estimated AGL</b> are hidden.'),
 Q('Blank, unlit or flickering?','Try a known-good USB cable and supply. <b>Unplug power</b> before checking wiring, especially display VCC to 3.3V and GND. Check that BOOT/RESET are not trapped. A new blank C3 needs firmware installed.'),
 Q('Repeated restarts or button trouble?','Check power, loose leads and shorts with USB unplugged. The BOOT actuator must spring back. Do not overtighten clamps or press on the glass.'),
 P('<b>When asking for help:</b> include the airline, airport, update age/ring color and a screen photo. Disconnect USB before taking wiring photos. Never share passwords.','small')]
back=[P('Help & project files','title'),P('The repository is the home for setup guidance, source code and project documentation.','deck'),
 H('Project repository'),P('<link href="'+REPO+'" color="#137C88"><b>github.com/Bones1982/<br/>ESP32-Plane-Radar</b></link>'),qr(),P('Scan to open the repository.','small'),
 P('Find the full user guide, FAQ, airport cycles, parts list and wiring diagram. Dedicated folders are reserved for printing files, CAD, assembly instructions and photographs. Model/photo files may still be pending.'),
 H('Restart or change settings'),P('Unplugging and reconnecting USB restarts the radar <b>without erasing Wi-Fi</b>. Trail history starts fresh. To change Wi-Fi or airline, hold BOOT <b>10 seconds</b>, then repeat setup; you must re-enter Wi-Fi.'),
 H('Updates'),P('Updates use a USB <b>data</b> cable. Follow <b>docs/BUILD.md</b> in the repository for build/upload instructions. The setup page closes after connection; there is no permanent LAN settings page or browser firmware upload.'),
 H('Project credit'),P('Customized by Brett Bonner from <link href="https://github.com/MatixYo/ESP32-Plane-Radar" color="#137C88">MatixYo/ESP32-Plane-Radar</link>. Wi-Fi setup uses <link href="https://github.com/tzapu/WiFiManager" color="#137C88">tzapu/WiFiManager</link>. Flight positions: adsb.fi. Airport pressure: aviationweather.gov.','small'),
 P('Independent hobby project; no airline affiliation or endorsement. Public airline version | December 6, 2026.','small')]
setup=[P('First-time setup','title'),P('For an assembled display with the public airline firmware already installed. No flight subscription is needed.','deck'),
 H('1  Power it on'),P('Use a reliable <b>5 V USB power source</b>, rated 1 A or more. The display shows a brief airline startup screen before connecting.'),
 H('2  Join setup Wi-Fi'),P('On your phone or computer, join <b>PlaneRadar-Setup</b>. A "No internet" message is expected; stay connected.'),
 H('3  Choose Wi-Fi and airline'),P('Open <b>http://192.168.4.1</b> if setup does not appear automatically. Choose your <b>2.4 GHz</b> network, enter its password and set the two-character airline code:'),
 T(['Code','Airline','Starts at'],[('UA','United','ORD'),('DL','Delta','ATL'),('AA','American','DFW'),('WN','Southwest','DAL'),('B6','JetBlue','JFK'),('AS','Alaska','SEA')],[36,123,67]),
 P('Codes are case-insensitive. UA is the initial default. Save; your phone can return to normal Wi-Fi. Airport centers, <b>50 NM</b> range and runway overlay are automatic.','small'),
 H('4  Let the data build'),P('After connection the key stays up for <b>30 seconds while data collects</b>. Wait, or short-click to show radar sooner. That click only dismisses the startup key.'),
 P('The chosen airline starts at its first airport each power-up. Targets may appear before useful trails. Airline and Wi-Fi settings are saved; trails begin a fresh session.'),
 P('<b>Several units?</b> Configure one at a time: waiting devices share the setup network name.','small')]
controls=[P('Button & target key','title'),P('Use the button that operates BOOT. Quick clicks differ from holds.','deck'),
 T(['Action','Result'],[('1 click','Next airport; closes key if open.'),('2 quick clicks','Toggle other-airliner (OA) markers.'),('3 quick clicks','Toggle color/direction key.'),('Hold 3 seconds','Show key; release when it appears.'),('Hold 10 seconds','Clear Wi-Fi and reopen setup.')],[77,149]),
 P('During the startup key, a short click only dismisses it. A brief response delay after single/double clicks is normal. Click rapidly for double/triple actions. The key may appear during a long hold; keep holding to reach reset.','small'),
 H('Airport cycle'),P('One click advances through the <b>selected airline\'s airports</b>, then wraps to the first. Each starts at its flagship/corporate airport. Southwest has eight operating locations. See <b>docs/AIRPORTS.md</b> for the full orders.'),
 H('Shapes and labels'),P('<b>Selected airline:</b> larger filled directional triangles and trails. <b>OA:</b> smaller hollow directional arrows when enabled, with no OA trails. OA markers start hidden.'),P('Flight-number labels, such as <b>DL123</b>, move into open space with leader lines. Labels can be omitted if no safe space exists. <b>Above 10 visible targets all labels hide</b>; visible OA counts toward the cutoff.'),
 H('Target colors: recent trend'),P('<font color="#087DCD"><b>Blue</b></font> = descending; <font color="#B47700"><b>gold</b></font> = climbing; <b>white/light gray</b> = level or insufficient trend.'),P('The last <b>20 pressure-altitude readings</b> need at least <b>two changes</b> in a direction. More decreases make blue; more increases make gold. Ties follow the latest unequal change. Equal readings do not count.'),
 P('Colors show altitude behavior, not a confirmed arrival or departure at that airport.','small')]
radar=[P('Radar, trails & data','title'),P('North-up view. The top airport code identifies the selected center.','deck'),
 H('Range and counters'),P('<b>50 NM is the radius</b>, not diameter: 92.6 km or about 57.5 ordinary miles. The range is fixed.'),P('The first row uses your chosen <b>airline code</b>. <b>OA</b> counts other recognized airliner equipment, excluding the selected mainline airline. OA counts remain visible when OA markers are hidden.'),P('Each row shows <b>T: total</b>, then blue/gold/white counts. Equipment is a practical filter, not proof of ownership; private/cargo airliner models can qualify. Marker capacity favors the selected airline.'),
 H('Whole-trail color: in order'),T(['Priority','Last reported altitude / rule'],[('1 - Blue','Below 2,000 ft estimated AGL.'),('2 - Gold','Otherwise above 10,000 ft corrected MSL.'),('3 - Trend','Otherwise use the 2-of-20 trend rule.'),('4 - White','Insufficient usable trend.')],[67,153]),
 P('The whole trail can recolor and differ from its target. Older sections fade and disappear after <b>up to 30 minutes</b>, subject to memory. Missing reports do not force all colors to white.'),
 H('Update age and warning ring'),P('The timer counts <b>up</b> since a successful report. <b>30-60 seconds:</b> yellow ring/background. <b>Over 60 seconds:</b> red ring/background. Age text stays white; fresh data clears warnings.'),P('Targets expire after about <b>two minutes</b> stale; trails remain longer. Only the selected airport collects data. Inactive airports have gaps; switching does not backfill missed flights.'),
 P('<b>AGL</b> estimates height above ground using pressure correction and approximate 2-km terrain. <b>MSL</b> is altitude above sea level. Water maps are simplified.','small'),
 P('<b>For interest and observation only.</b> Public-feed positions, trends and estimated altitudes are not for navigation or operational decisions.','small')]
c=canvas.Canvas(str(OUT),pagesize=(792,612));c.setTitle('Airline Radar - Trifold User Guide');c.setAuthor('Brett Bonner');c.setSubject('Public multi-airline radar setup, controls, troubleshooting and repository')
folds(c,[260,526]);panel(c,0,260,faq,'outside FAQ');panel(c,260,266,back,'outside project')
x=526;c.setFillColor(NAVY);c.roundRect(x+18,18,230,576,10,stroke=0,fill=1)
c.setFillColor(colors.HexColor('#83CCD0'));c.setFont('GuideBold',9);c.drawString(x+31,560,'PUBLIC AIRLINE EDITION')
c.setFillColor(WHITE);c.setFont('GuideBold',28);c.drawString(x+31,512,'Airline');c.drawString(x+31,478,'Radar')
c.setFont('Guide',10);c.drawString(x+31,449,'USER GUIDE + QUICK FIXES')
c.saveState();cx=x+133;cy=332;c.setStrokeColor(colors.HexColor('#4F8797'));c.setLineWidth(.8);c.circle(cx,cy,78);c.circle(cx,cy,39);c.setStrokeColor(colors.HexColor('#2B5366'));c.line(cx-76,cy,cx+76,cy);c.line(cx,cy-76,cx,cy+76)
for dx,dy,color in [(-44,-12,BLUE),(22,-42,colors.HexColor('#FFCE50')),(-15,42,WHITE)]:
 c.setStrokeColor(color);c.setLineWidth(1.2);p=c.beginPath();p.moveTo(cx,cy);p.curveTo(cx+dx*.2,cy+dy*.9,cx+dx*.8,cy+dy*.6,cx+dx,cy+dy);c.drawPath(p)
 c.setFillColor(color);p=c.beginPath();p.moveTo(cx+dx+5,cy+dy+1);p.lineTo(cx+dx-4,cy+dy+4);p.lineTo(cx+dx-3,cy+dy-4);p.close();c.drawPath(p,stroke=0,fill=1)
c.setFillColor(WHITE);c.circle(cx,cy,2,stroke=0,fill=1);c.setFont('Guide',8);c.drawCentredString(cx,cy+85,'N');c.drawCentredString(cx,cy-95,'50 NM');c.restoreState()
c.setFillColor(WHITE);c.setFont('GuideBold',12);c.drawString(x+31,197,'Power. Connect. Watch.')
c.setFont('Guide',8.5)
for y,t in [(173,'Six airline choices'),(155,'Airline-specific airport cycles'),(137,'Up to 30 minutes of fading trails')]:c.drawString(x+31,y,t)
c.setStrokeColor(colors.HexColor('#406279'));c.line(x+31,112,x+235,112)
c.setFont('Guide',8);c.drawString(x+31,90,'Public firmware | December 6, 2026');c.drawString(x+31,74,'Setup instructions are inside.');c.drawString(x+31,58,'Project link and QR code on the back.')
c.showPage();folds(c,[266,532]);panel(c,0,266,setup,'inside setup');panel(c,266,266,controls,'inside controls');panel(c,532,260,radar,'inside radar');c.save()
r=PdfReader(str(OUT));writer=PdfWriter();writer.clone_document_from_reader(r)
writer._root_object[NameObject('/ViewerPreferences')]=DictionaryObject({NameObject('/Duplex'):NameObject('/DuplexFlipShortEdge'),NameObject('/PrintScaling'):NameObject('/None'),NameObject('/DisplayDocTitle'):BooleanObject(True)})
p=OUT.with_suffix('.prepared.pdf')
with p.open('wb') as f:writer.write(f)
p.replace(OUT)
r=PdfReader(OUT);assert len(r.pages)==2
for page in r.pages:
 assert tuple(map(float,(page.mediabox.width,page.mediabox.height)))==(792,612)
 text=page.extract_text();assert len(text)>2500
 assert 'Print and fold' not in text and 'Christmas' not in text and 'bb48' not in text
print(OUT.resolve());print('Verified two landscape Letter pages, six panels; no overflow.')
