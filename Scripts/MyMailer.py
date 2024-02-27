import os


#Function to send a mail in case of a problem
def sendmail(job, final, msg):
    import smtplib
    fromaddr = os.environ["USER"] + "@in2p3.fr"
    toaddrs = os.environ["USER"] + "@in2p3.fr"
    theMessage = """From: JobBabysitter <""" + fromaddr + """>
To: Job submetter <""" + toaddrs + """>
Subject: """ + final + """ for job """ + job + """ 

""" + msg + """


Good Luck with this !
"""
    server = smtplib.SMTP("srelay.in2p3.fr")
    server.starttls()
    server.sendmail(fromaddr, toaddrs, theMessage)
    server.quit()
    pass
