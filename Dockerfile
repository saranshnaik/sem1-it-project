# Employee Management System (C). Builds project.c, the final version; main.c and sample.c are earlier drafts.
FROM debian:trixie-slim@sha256:8aa5a7bf5a1955bddbe7d74fcdd0b91ab30e74362a8b73af672b0481b35b44a0 AS build
RUN apt-get update \
    && apt-get install -y --no-install-recommends gcc libc6-dev \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /src
COPY project.c .
RUN gcc -O2 -o ems project.c

FROM debian:trixie-slim@sha256:8aa5a7bf5a1955bddbe7d74fcdd0b91ab30e74362a8b73af672b0481b35b44a0 AS runtime
RUN useradd --uid 10001 --no-create-home --shell /usr/sbin/nologin app \
    && mkdir -p /app/data \
    && chown app:app /app/data
COPY --from=build /src/ems /app/ems
# Sample records. Mount a volume on /app/data to keep your own data between runs.
COPY --chown=app:app employee_data.txt /app/data/employee_data.txt
WORKDIR /app/data
USER app
ENTRYPOINT ["/app/ems"]
