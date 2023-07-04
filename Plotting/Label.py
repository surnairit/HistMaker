from ROOT import TLatex, gPad

def ATLASLabel(x,y,text,color=1):

      l = TLatex()
      l.SetNDC()
      l.SetTextFont(72)
      l.SetTextColor(color)
      l.SetTextSize(0.045)

      delx = 0.115*550*gPad.GetWh()/(472*gPad.GetWw())
      
      l.DrawLatex(x,y,"ATLAS")

      if (text):
          p = TLatex()
          p.SetNDC()
          p.SetTextSize(0.045)
          p.SetTextFont(42)
          p.SetTextColor(color)
          p.DrawLatex(x+delx,y,text)

def myText(x,y,text, color = 1):
    l = TLatex()
    l.SetTextSize(0.045)
    l.SetNDC()
    l.SetTextColor(color)
    l.DrawLatex(x,y,text)
