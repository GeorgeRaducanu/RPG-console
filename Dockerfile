FROM debian:bookworm-slim

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        ca-certificates \
        cloc \
        cmake \
        clangd \
        cppcheck \
        g++ \
        ninja-build \
        nodejs \
        npm \
        pmccabe \
        python3 \
        python3-venv \
        universal-ctags \
    && rm -rf /var/lib/apt/lists/*

RUN python3 -m venv /opt/metrics-venv \
    && /opt/metrics-venv/bin/pip install --no-cache-dir lizard \
    && npm install --global jscpd

ENV PATH="/opt/metrics-venv/bin:${PATH}"
WORKDIR /workspace

CMD ["sh", "scripts/run_metrics.sh"]
