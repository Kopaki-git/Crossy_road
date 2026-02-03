FROM debian:latest

RUN apt-get update -qq && apt-get install -qq -y make build-essential

COPY . /app
WORKDIR /app

RUN chmod +x ./install-dep.sh && ./install-dep.sh