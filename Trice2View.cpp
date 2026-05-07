// Trice2View.cpp : implementation of the CTrice2View class
//

#include "stdafx.h"
#include "Trice2.h"

#include "Trice2Doc.h"
#include "Trice2View.h"

#include "gl\gl.h"
#include "gl\glu.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTrice2View

IMPLEMENT_DYNCREATE(CTrice2View, CGLEnabledView)

BEGIN_MESSAGE_MAP(CTrice2View, CGLEnabledView)
	//{{AFX_MSG_MAP(CTrice2View)
	ON_COMMAND(ID_VIEW_DATADLG, OnViewDataDlg)
	ON_COMMAND(ID_VIEW_VIEWDLG, OnViewViewDlg)
	ON_WM_TIMER()
	ON_WM_LBUTTONDOWN()
	ON_COMMAND(ID_VIEW_CALCDLG, OnViewCalcDlg)
	ON_COMMAND(ID_VIEW_MEASUREDLG, OnViewMeasureDlg)
	//}}AFX_MSG_MAP
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CGLEnabledView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CGLEnabledView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CGLEnabledView::OnFilePrintPreview)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTrice2View construction/destruction

CTrice2View::CTrice2View()
{
	// TODO: add construction code here
  timerRunning = 0;
}

CTrice2View::~CTrice2View()
{
}

BOOL CTrice2View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CTrice2View drawing

/*void CTrice2View::OnDraw(CDC* pDC)
{
	CTrice2Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	// TODO: add draw code for native data here
}*/

/////////////////////////////////////////////////////////////////////////////
// CTrice2View printing

BOOL CTrice2View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CTrice2View::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CTrice2View::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

void CTrice2View::OnDrawGL(void)
{
  OnDrawGL(false, NULL);
}

void CTrice2View::OnDrawGL(bool select, CPoint *point)
{
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  glClearColor(
      ((float)(255 & d->VBgColor))/255.0f,
      ((float)(65280 & d->VBgColor))/65280.0f,       
      ((float)(16711680 & d->VBgColor))/16711680.0f,
      0.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  CRect rect;
  GetClientRect(rect);

  if (select)
  {
    GLint viewport[4] = {0, 0, rect.bottom, rect.right};
    glGetIntegerv(GL_VIEWPORT, viewport);

    gluPickMatrix((GLdouble)point->x, (GLdouble)(rect.bottom - point->y), 100.0, 100.0, viewport);
  }
  double aspect = (double)rect.Width()/(double)rect.Height();
  if (aspect > 1.0f)
    glOrtho(-aspect, aspect, -1, 1, -1, 1);
  else
    glOrtho(-1, 1, -(1/aspect), 1/aspect, -1, 1);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  /*****/
     
  Hke *hke = NULL;
  //Intensity *I = NULL;

  int count = d->DHke.GetSize();
  if (count == 0)return; // no items to draw
  
  Hke *hke0 = (Hke *)d->DHke[0];

  glScalef(0.003f, 0.003f, 0.003f);
  
  // zoom
  glScaled(
    d->VZoom/100.0f,
    d->VZoom/100.0f,
    d->VZoom/100.0f);
  glColor3d(1.0f, 1.0f, 1.0f);

  // rotate view
  if (d->VRotateX > 999)d->VRotateX -=65536;
  if (d->VRotateY > 999)d->VRotateY -=65536;
  if (d->VRotateZ > 999)d->VRotateZ -=65536;
  
  if (d->VRotateX != 0 || d->VRotateY != 0 || d->VRotateZ != 0)
    glRotated(
      d->VRotateDeg,
      d->VRotateX, d->VRotateY, d->VRotateZ);

  // animation
  if (d->VAnimate)
  {
    if (timerRunning == 0)
    {
      SetTimer(1, 1, NULL);
      timerRunning = 1;
    }
    if (d->VRotateDeg < 359)
      d->VRotateDeg += d->VAnimateSpeed;
    else
      d->VRotateDeg -= 360+d->VAnimateSpeed;
  }
  else
  {
    if (timerRunning)
      KillTimer(1);
    timerRunning = 0;
  }
  
  // draw A-axis
  if (d->VShowA == 1 && (void *)hke0 != (void *)-1)
  {
    glBegin(GL_LINES);
      glVertex3d(0.0f, 0.0f, 0.0f);
      glVertex3d(
        hke0->a1*((double)d->VShowASize/100.0f),
        hke0->a2*((double)d->VShowASize/100.0f),
        0); // since rotating the base-hke is disabled, it will always lie on the z-axis    
    glEnd();
  }
  // draw rotation vector
  if (d->VRotateShow == 1 && (void *)hke0 != (void *)-1)
  {
    glBegin(GL_LINES);
      glVertex3d(0.0f, 0.0f, 0.0f);
      if (d->VRotateX > 999)d->VRotateX -=65536;
      if (d->VRotateY > 999)d->VRotateY -=65536;
      if (d->VRotateZ > 999)d->VRotateZ -=65536;

      glVertex3i(d->VRotateX, d->VRotateY, d->VRotateZ);
    glEnd();
  }  
  // draw xyz-axis  
  if (d->VShowX == 1)
  {
    glBegin(GL_LINES);
      glVertex3d(0.0f, 0.0f, 0.0f);
      glVertex3d(
        d->VShowXSize,
        0,
        0);
    glEnd();
  }
  if (d->VShowY == 1)
  {
    glBegin(GL_LINES);
      glVertex3d(0.0f, 0.0f, 0.0f);
      glVertex3d(
        0,
        d->VShowYSize,
        0);
    glEnd();
  }
  if (d->VShowZ == 1)
  {
    glBegin(GL_LINES);
      glVertex3d(0.0f, 0.0f, 0.0f);
      glVertex3d(
        0,
        0,
        d->VShowZSize);
    glEnd();
  } 

  // draw measure-line
  if (d->MShow)
  {
    glBegin(GL_LINES);
      glColor3f(1.0f, 0.0f, 0.0f);
      glVertex3d(d->MVertex1.x, d->MVertex1.y, d->MVertex1.z);
      glVertex3d(d->MVertex2.x, d->MVertex2.y, d->MVertex2.z);

      glColor3f(0.0f, 0.0f, 1.0f);
      glVertex3d(d->MVertex2.x, d->MVertex2.y, d->MVertex2.z);
      glVertex3d(d->MVertex3.x, d->MVertex3.y, d->MVertex3.z);
    glEnd();
  }
  
  // draw cell edge
  if (d->CShow && d->CVectorList.GetSize() >= 3)
  {
    glBegin(GL_LINES);
      // vector 1
      glColor3f(0.0f, 1.0f, 0.0f);
      glVertex3d(0, 0, 0);
      glVertex3d(d->CVectorList[0]->x, d->CVectorList[0]->y, d->CVectorList[0]->z); // a

      // vector 2
      glColor3f(1.0f, 1.0f, 0.0f);
      glVertex3d(0, 0, 0);
      glVertex3d(d->CVectorList[1]->x, d->CVectorList[1]->y, d->CVectorList[1]->z); // b

      // vector 3
      glColor3f(1.0f, 0.0f, 1.0f);
      glVertex3d(0, 0, 0);
      glVertex3d(d->CVectorList[2]->x, d->CVectorList[2]->y, d->CVectorList[2]->z); // c
    glEnd();
    if (d->CAsBox) // fill in the other lines in the box... all white...
    {
      glBegin(GL_LINES);
        glColor3f(1.0f, 1.0f, 1.0f);
        // a, a+b
        glVertex3d(
          d->CVectorList[0]->x, 
          d->CVectorList[0]->y, 
          d->CVectorList[0]->z); // a
        glVertex3d(
          d->CVectorList[0]->x+d->CVectorList[1]->x, 
          d->CVectorList[0]->y+d->CVectorList[1]->y, 
          d->CVectorList[0]->z+d->CVectorList[1]->z); // a+b
        // a, a+c
        glVertex3d(
          d->CVectorList[0]->x, 
          d->CVectorList[0]->y, 
          d->CVectorList[0]->z); // a
        glVertex3d(
          d->CVectorList[0]->x+d->CVectorList[2]->x, 
          d->CVectorList[0]->y+d->CVectorList[2]->y, 
          d->CVectorList[0]->z+d->CVectorList[2]->z); // a+c
        // b, a+b
        glVertex3d(
          d->CVectorList[1]->x, 
          d->CVectorList[1]->y, 
          d->CVectorList[1]->z); // b
        glVertex3d(
          d->CVectorList[0]->x+d->CVectorList[1]->x, 
          d->CVectorList[0]->y+d->CVectorList[1]->y, 
          d->CVectorList[0]->z+d->CVectorList[1]->z); // a+b
        // b, b+c
        glVertex3d(
          d->CVectorList[1]->x, 
          d->CVectorList[1]->y, 
          d->CVectorList[1]->z); // b
        glVertex3d(
          d->CVectorList[1]->x+d->CVectorList[2]->x, 
          d->CVectorList[1]->y+d->CVectorList[2]->y, 
          d->CVectorList[1]->z+d->CVectorList[2]->z); // b+c
        // c, a+c
        glVertex3d(
          d->CVectorList[2]->x, 
          d->CVectorList[2]->y, 
          d->CVectorList[2]->z); // c
        glVertex3d(
          d->CVectorList[0]->x+d->CVectorList[2]->x, 
          d->CVectorList[0]->y+d->CVectorList[2]->y, 
          d->CVectorList[0]->z+d->CVectorList[2]->z); // a+c
        // c, b+c
        glVertex3d(
          d->CVectorList[2]->x, 
          d->CVectorList[2]->y, 
          d->CVectorList[2]->z); // c
        glVertex3d(
          d->CVectorList[1]->x+d->CVectorList[2]->x, 
          d->CVectorList[1]->y+d->CVectorList[2]->y, 
          d->CVectorList[1]->z+d->CVectorList[2]->z); // b+c
        // a+b+c, a+b
        glVertex3d(
          d->CVectorList[0]->x+d->CVectorList[1]->x+d->CVectorList[2]->x, 
          d->CVectorList[0]->y+d->CVectorList[1]->y+d->CVectorList[2]->y, 
          d->CVectorList[0]->z+d->CVectorList[1]->z+d->CVectorList[2]->z); // a+b+c
        glVertex3d(
          d->CVectorList[0]->x+d->CVectorList[1]->x, 
          d->CVectorList[0]->y+d->CVectorList[1]->y, 
          d->CVectorList[0]->z+d->CVectorList[1]->z); // a+b
        // a+b+c, a+c
        glVertex3d(
          d->CVectorList[0]->x+d->CVectorList[1]->x+d->CVectorList[2]->x, 
          d->CVectorList[0]->y+d->CVectorList[1]->y+d->CVectorList[2]->y, 
          d->CVectorList[0]->z+d->CVectorList[1]->z+d->CVectorList[2]->z); // a+b+c
        glVertex3d(
          d->CVectorList[0]->x+d->CVectorList[2]->x, 
          d->CVectorList[0]->y+d->CVectorList[2]->y, 
          d->CVectorList[0]->z+d->CVectorList[2]->z); // a+c
        // a+b+c, b+c
        glVertex3d(
          d->CVectorList[0]->x+d->CVectorList[1]->x+d->CVectorList[2]->x, 
          d->CVectorList[0]->y+d->CVectorList[1]->y+d->CVectorList[2]->y, 
          d->CVectorList[0]->z+d->CVectorList[1]->z+d->CVectorList[2]->z); // a+b+c
        glVertex3d(
          d->CVectorList[1]->x+d->CVectorList[2]->x, 
          d->CVectorList[1]->y+d->CVectorList[2]->y, 
          d->CVectorList[1]->z+d->CVectorList[2]->z); // b+c
      glEnd();
    }
    // -boc tesselate the vectors over the non-clipped space...
    // 1) get all the clipping volume
    // 2) make a loop tessalating the vectors all over the place, 
    //    if tesselating outside cube, break and start over on a new direction

  }
    
  glEnable(GL_POINT_SMOOTH);
  
  // draw origin (0,0,0)
  glLoadName(1);
  glPointSize(4.0f);
  glColor3d(1.0f, 0.0f, 0.0f);
  glBegin(GL_POINTS);
  glVertex3d(0.0f, 0.0f, 0.0f);
  glEnd();        
  
  glPointSize(50.0f);          
  glColor3d(1.0f, 1.0f, 1.0f);
  glBegin(GL_POINTS);
  glVertex3d(0.0f, 0.0f, 0.0f);
  glEnd();
    
  // draw points
  for (int i = 0; i < count; i++)
  { 
    hke = (Hke *)d->DHke[i];
    // rotate and scale so all A-vectors are the same
    if (hke->axisHke >= count)hke0 = d->DHke[0];
    else hke0 = (Hke *)d->DHke[hke->axisHke];
    
    Intensity 
      *src = new Intensity(hke->axisH, hke->axisK, 1),
      *dest = new Intensity(hke->axisH2, hke->axisK2, 1);

    if (hke->compRotate == 0.0f || hke->compScale == 0.0f)
    {                          
      if (src->y == 0 || src->x == 0)
      {
        src->x = hke->a1*src->h + hke->b1*src->k;
        src->y = hke->a2*src->h + hke->b2*src->k;
      }
      if (dest->y == 0 || dest->x == 0)
      {
        dest->x = hke0->a1*dest->h + hke0->b1*dest->k;
        dest->y = hke0->a2*dest->h + hke0->b2*dest->k;
      }

      hke->compRotate = ((atan(src->y/src->x) - atan(dest->y/dest->x))/pi)*180.0f;
      hke->compScale = //length of hke0->a / length of hke->a
        sqrt(pow(dest->x, 2) + pow(dest->y, 2)) / // length of hke0->a
        sqrt(pow(src->x, 2) + pow(src->y, 2));  // length of hke->a
    }  
    glRotated(
      -(hke->compRotate),
      0.0f, 0.0f, 1.0f);
    glScaled(hke->compScale, hke->compScale, hke->compScale);

    delete src;
    delete dest;
        
    // tilt
    glRotated((double)hke->tilt/10.0f, hke->a1, hke->a2, 0);

    // scale (devide with 100 because its in per cent)
    glScaled(
      (double)hke->scaling/1000.0f,
      (double)hke->scaling/1000.0f,
      (double)hke->scaling/1000.0f);

    glPointSize(1.0f);
        
    // fix color
    glColor3d(
      ((double)(255 & hke->color))/255.0f,
      ((double)(65280 & hke->color))/65280.0f,       
      ((double)(16711680 & hke->color))/16711680.0f);

    // draw diffractogram
    Intensity *I;
    int size = hke->IList.GetSize();
    for (int i = 0; i < size; i++)
    { 
      I = hke->IList[i];
      if (I == NULL)
        continue;
      if (I->y == 0 || I->x == 0)
      {
        I->x = hke->a1*I->h + hke->b1*I->k;
        I->y = hke->a2*I->h + hke->b2*I->k;
      }

      // fix size...
      // -boc optionally disable this...
      if (I->pointSize == 0)
        I->pointSize = (float)sqrt(I->I)/3.0f;

      glPointSize(I->pointSize);
      
      // -boc
      glLoadName(i*0x1000000 | I->h*0x1000 | I->k);
      glBegin(GL_POINTS);
        glVertex3d(I->x, I->y, 0.0f);        
      glEnd();
    }

    // reset tilt
    glRotated(-((double)hke->tilt/10.0f), hke->a1, hke->a2, 0);

    // reset scaling (devide with 100 because its in per cent)
    glScaled(
      1.0f/((double)hke->scaling/1000.0f),
      1.0f/((double)hke->scaling/1000.0f),
      1.0f/((double)hke->scaling/1000.0f));

    // -boc what does this do?
    if ((void *)hke->IList[0] != (void *)I)
    {
      glRotated(
        hke->compRotate,
        0.0f, 0.0f, 1.0f);
      glScaled(1/hke->compScale, 1/hke->compScale, 1/hke->compScale);
    }
  }
}

/////////////////////////////////////////////////////////////////////////////
// CTrice2View diagnostics

#ifdef _DEBUG
void CTrice2View::AssertValid() const
{
	CView::AssertValid();
}

void CTrice2View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CTrice2Doc* CTrice2View::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTrice2Doc)));
	return (CTrice2Doc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTrice2View message handlers

void CTrice2View::OnView(CDocTemplate *docTemp) 
{
	ASSERT_VALID(docTemp);
  CMDIChildWnd *active = ((CMDIFrameWnd *)AfxGetMainWnd())->MDIGetActive();
  if (active == NULL)
  {
    AfxMessageBox(AFX_IDP_COMMAND_FAILURE);
    return;
  }
  CFrameWnd *frame = docTemp->CreateNewFrame(GetDocument(), active);
  if (frame == NULL)
  {
    AfxMessageBox(AFX_IDP_COMMAND_FAILURE);
    return;
  }

  docTemp->InitialUpdateFrame(frame, GetDocument());
}

void CTrice2View::OnViewDataDlg() 
{
  CDocTemplate *docTemp = ((CTrice2App *)AfxGetApp())->m_pDataDlgTemplate;
  OnView(docTemp);
}

void CTrice2View::OnViewViewDlg() 
{
	CDocTemplate *docTemp = ((CTrice2App *)AfxGetApp())->m_pViewDlgTemplate;

  OnView(docTemp);
}

void CTrice2View::OnViewCalcDlg() 
{
	CDocTemplate *docTemp = ((CTrice2App *)AfxGetApp())->m_pCalcDlgTemplate;

  OnView(docTemp);
}

void CTrice2View::OnViewMeasureDlg() 
{
	CDocTemplate *docTemp = ((CTrice2App *)AfxGetApp())->m_pMeasureDlgTemplate;

  OnView(docTemp);
}

void CTrice2View::OnTimer(UINT nIDEvent) 
{
  GetDocument()->UpdateAllViews(NULL);
	
	CGLEnabledView::OnTimer(nIDEvent);
}

void CTrice2View::OnLButtonDown(UINT nFlags, CPoint point) 
{
  // -boc 
  return;

  if (bBusy)
  {
    // wait until not busy
    MessageBox("busy drawing");
    return;
  }
  bBusy = TRUE;
  char buf[100];
  
  GLint hits;
  GLuint selectBuf[256];
  
  glSelectBuffer(256, selectBuf);

  glRenderMode(GL_SELECT);
  
  glInitNames();
  glPushName(0);
  // set correspondence between window and OGL viewport
  //glViewport(0,0,rect.right,rect.bottom);
    
  // update the camera
	//glPushMatrix();
    
  // Draw the scene 
  OnDrawGL(true, &point);
  //glPopMatrix();
  //glFlush();
    
  //glGetIntegerv(GL_RENDER_MODE, &mode);
  // -boc glGetError always returns GL_INVALID_OPERATION 
  // if opengl32.lib, but always 0 when opengl.lib
  
  hits = glRenderMode(GL_RENDER);
  
  if (hits < 0)MessageBox("Overflow");
  //processHits(hits, selectBuf);
  if (hits == 0)
  {
    //if (selectBuf[0] != 0)MessageBox("satan");
    sprintf(buf, "%i %i", point.x, point.y);
    MessageBox(buf);
  }
  else 
  {
    /*int 
      whatHke = (closest & 0xFF000000)/0x1000000,
      h = (closest & 0x00FFF000)/0x1000,
      k = (closest & 0x00000FFF);*/
    
  //sprintf(buf, "%i %i %i %i", _hits, whatHke, h, k);
    sprintf(buf, "hits: %i", hits);
    MessageBox(buf);
  }
	
	CGLEnabledView::OnLButtonDown(nFlags, point);

  bBusy = FALSE;
}