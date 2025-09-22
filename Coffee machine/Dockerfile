FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update \
 && apt-get install -y --no-install-recommends \
      socat \
      libstdc++6 \
      ca-certificates \
 && rm -rf /var/lib/apt/lists/*

RUN groupadd -r ctf && useradd -r -g ctf -s /usr/sbin/nologin -m ctf

WORKDIR /ctf

COPY main ./main
COPY flag.txt ./flag.txt
COPY run.sh ./run.sh

RUN chown -R ctf:ctf /ctf \
 && chmod 750 /ctf \
 && chmod 750 /ctf/main \
 && chmod 750 /ctf/run.sh \
 && chmod 640 /ctf/flag.txt

USER ctf

EXPOSE 1338/tcp

ENTRYPOINT ["socat", "TCP-LISTEN:1338,reuseaddr,fork", "EXEC:./run.sh"]