FROM fedora:44
RUN dnf install -y npm

WORKDIR /srv/frontend

COPY packages/frontend .
RUN npm install

CMD ["npm", "run", "dev", "--", "--host"]
