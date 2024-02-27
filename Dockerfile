FROM atlas/centos7-atlasos


ARG CERN_USER=ALOIS
ARG SERVICE_PASS=KABELSCHACHT

ADD . /atlas-physics/sm/wz/mw-lowmu/HistMaker
WORKDIR /atlas-physics/sm/wz/mw-lowmu/HistMaker

#RUN sudo yum -y install sshpass
RUN source setup.sh &&  \     
    echo "${SERVICE_PASS}" | kinit ${CERN_USER}@CERN.CH  && \
    sudo chown -R atlas /atlas-physics && \
    cd Processing && \
    source compile.sh && \
    kdestroy -A && \
    rm -rf ~/.ssh/ 
