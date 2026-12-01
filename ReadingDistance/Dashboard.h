#pragma once

static const char dashboard[] = R"HTML(<!doctype html>
<html lang="zh-Hant">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>閱讀距離提醒</title>
<style>
  * { box-sizing: border-box; }
  body { margin: 0; min-height: 100vh; display: grid; place-items: center; padding: 24px;
    background: #edf1ef; color: #172725; font: 1rem system-ui, sans-serif; }
  main { width: min(100%, 33rem); padding: clamp(1rem, 5vw, 2.5rem); border-radius: 24px;
    background: #fff; box-shadow: 0 16px 50px #17272512; }
  h1 { margin: 0 0 1.5rem; font-size: 1.5rem; }
  .reading { --ink: #40504f; --wash: #edf1f1; background: var(--wash);
    color: var(--ink); border-radius: 16px; padding: 1.5rem; text-align: center; }
  .reading[data-state="good"] { --ink: #12543f; --wash: #def2e9; }
  .reading[data-state="near"] { --ink: #704800; --wash: #fff0c9; }
  .reading[data-state="close"] { --ink: #942b2e; --wash: #ffe1e1; }
  #value { font-size: clamp(2rem, 10vw, 4rem); font-weight: 750; font-variant-numeric: tabular-nums; }
  #status { margin: .5rem 0 0; font-weight: 700; }
  dl { margin: 1rem 0 0; }
  dl div { display: flex; flex-wrap: wrap; justify-content: space-between; gap: .25rem 1rem;
    padding: .8rem 0; border-bottom: 1px solid #e4ebe8; }
  dd { margin: 0; }
</style>
</head>
<body>
<main>
  <h1>閱讀距離提醒</h1>
  <section class="reading" aria-label="即時距離">
    <div><span id="value">—</span> cm</div>
    <p id="status" role="status">正在連線</p>
  </section>
  <dl>
    <div><dt>閱讀距離良好</dt><dd>60 cm 以上</dd></div>
    <div><dt>閱讀距離稍近</dt><dd>45 cm 以上、未滿 60 cm</dd></div>
    <div><dt>閱讀距離過近</dt><dd>未滿 45 cm</dd></div>
  </dl>
</main>
<script>
  const panel = document.querySelector('.reading');
  const value = document.querySelector('#value');
  const status = document.querySelector('#status');

  function render(distance, offline = false) {
    const valid = Number.isFinite(distance) && distance >= 2 && distance <= 400;
    const [state, label] = offline ? ['', '連線中斷，正在重試']
      : !valid ? ['', '未取得有效距離']
      : distance >= 60 ? ['good', '閱讀距離良好']
      : distance >= 45 ? ['near', '閱讀距離稍近']
      : ['close', '閱讀距離過近'];
    panel.dataset.state = state;
    value.textContent = valid && !offline ? distance.toFixed(2) : '—';
    if (status.textContent !== label) status.textContent = label;
  }

  async function refresh() {
    const controller = new AbortController();
    const timeout = setTimeout(() => controller.abort(), 2000);
    try {
      const response = await fetch('/api/distance', { signal: controller.signal });
      if (!response.ok) throw new Error('Distance request failed');
      const { distanceCm } = await response.json();
      render(distanceCm);
    } catch {
      render(null, true);
    } finally {
      clearTimeout(timeout);
      setTimeout(refresh, 300);
    }
  }
  refresh();
</script>
</body>
</html>
)HTML";
