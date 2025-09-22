FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update \
 && apt-get install -y --no-install-recommends socat ca-certificates \
 && rm -rf /var/lib/apt/lists/*

RUN groupadd -r ctf && useradd -r -g ctf -s /usr/sbin/nologin -m ctf

WORKDIR /ctf

COPY main ./main
COPY flag.txt ./flag.txt

RUN chown -R ctf:ctf /ctf \
 && chmod 750 /ctf \
 && chmod 750 /ctf/main \
 && chmod 640 /ctf/flag.txt

USER ctf

EXPOSE 1337

ENTRYPOINT ["socat", "TCP-LISTEN:1337,reuseaddr,fork", "EXEC:./main"]