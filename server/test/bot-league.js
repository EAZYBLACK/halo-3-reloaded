// No game launches, network or real profiles. Exercise daily quotas and replay-safe accounting.
'use strict';
const assert = require('node:assert/strict');
const fs = require('fs');
const os = require('os');
const path = require('path');
const { plan, exchange, apply, poll, botId } = require('../bot-league');

const dayMs = 86400000;
const day = Math.floor(Date.now() / dayMs);
const midnight = (day + 1) * dayMs;
const now = midnight - 1800000;
const ids = Array.from({ length: 1000 }, (_, i) => botId(i + 1));
assert.equal(new Set(ids).size, 1000);
assert.equal(ids[0], '0009B07000008001');
assert.equal(ids[149], '0009B07000008096');
assert.equal(ids[150], '0009B07000008100');
assert.equal(ids[999], '0009B07000008451');
assert.throws(() => botId(1001));
assert.throws(() => botId(0));

for (let d = day; d < day + 90; ++d) {
    const counts = Array(1000).fill(0);
    const schedule = plan(d);
    assert.equal(schedule.length, 1250);
    for (const [index, fixture] of schedule.entries()) {
        assert.equal(fixture.id, d + '-' + index);
        assert.equal(Math.floor(fixture.due / dayMs), d);
        assert.equal(new Set(fixture.players).size, 6);
        for (const n of fixture.players) counts[n - 1]++;
    }
    assert.equal(Math.min(...counts), 5);
    assert.equal(Math.max(...counts), 10);
}
const jobs = plan(day);
assert.deepEqual(plan(day), jobs);
assert.notDeepEqual(plan(day + 1)[0].players, jobs[0].players);
const won = (j) => ({ ...j, scores: [25, 21, 12, 10, 8, 5], ticks: 3200 });
const first = won(jobs[0]);
const firstId = botId(first.players[0]);
const stats = new Map([[firstId, { 1: { 4: 200, 5: 4, 7: 49, 9: 212, 10: 219 }, 3: { 1: 7 } }],
    ['human', { 1: { 4: 200 } }]]);
const ctx = {
    stats, matches: new Map(), log: () => {},
    rules: { beta: .5, tau: .02, multiplier: 4, wins: [0, 1, 2, 5, 9], thresholds: [0, 10, 20],
        games: [10, 30, 80, 90], skill: [80, 80, 80, 80, 90, 100], quality: [10, 20, 50, 80, 100] },
    rateCounted(players) {
        for (const p of players) {
            assert.ok(p.weight >= 1 && p.weight <= 100);
            p.newMu = p.mu + (p.place > 10 ? .02 : -.02);
            p.newSigma = p.sigma * .98;
        }
        return true;
    }
};
for (const invalid of [{ ticks: 1 }, { map: -1 }, { scores: [1, 2] }, { players: Array(6).fill(1) },
    { players: ['human', ...first.players.slice(1)] }, { scores: [3, 3, 2, 2, 1, 1] }])
    assert.throws(() => apply({ ...first, ...invalid }, now, ctx));
assert.throws(() => apply(first, now + 2 * dayMs, ctx));
assert.throws(() => apply(won(jobs[3]), day * dayMs, ctx));

const temp = fs.mkdtempSync(path.join(os.tmpdir(), 'h3league-'));
try {
    assert.deepEqual(exchange(first, now, temp), { offline: true });
    poll(ctx, now, temp);
    fs.utimesSync(path.join(temp, 'ready'), now / 1000, now / 1000);
    assert.deepEqual(exchange(null, now, temp).job, jobs[0]);
    assert.deepEqual(exchange(null, now + 65000, temp), { offline: true });
    assert.deepEqual(exchange(first, now, temp).job, jobs[1]);
    const active = { closed: 0 };
    ctx.matches.set('live', { opened: now - 100, stats: new Map([[firstId, active]]) });
    poll(ctx, now, temp);
    assert.equal(stats.get(firstId)[1][4], 200);
    active.closed = now - 610000;
    ctx.flush = () => { throw Error('simulated stop after saving'); };
    assert.throws(() => poll(ctx, now, temp), /simulated stop/);
    assert.ok(active.leagueClosed);
    ctx.flush = () => {};
    ctx.stats = new Map(Object.entries(JSON.parse(JSON.stringify(Object.fromEntries(stats)))));
    poll(ctx, now, temp);
    assert.equal(apply(first, now, ctx), 'duplicate');
    assert.ok(fs.existsSync(path.join(temp, first.id + '.done')));
    assert.equal(ctx.stats.get(firstId)[1][4], 201);
    assert.equal(ctx.stats.get(firstId)[1][7], 49);
    assert.equal(ctx.stats.get(firstId)[1][5], 4);
    assert.equal(ctx.stats.get(firstId)[3][1], 7);
    for (const job of jobs.slice(1))
        assert.equal(apply(won(job), now, ctx), 'counted');
    for (const id of ids) {
        const r = ctx.stats.get(id), n = r.botLeague.length;
        assert.ok(n >= 5 && n <= 10);
        assert.equal(r[11][1], n);
        assert.equal(r[1][10], n + (id === firstId ? 219 : 0));
        assert.equal(r[1][4], r[11][3] + (id === firstId ? 200 : 0));
    }
    assert.deepEqual(ctx.stats.get('human'), { 1: { 4: 200 } });
    fs.utimesSync(path.join(temp, 'ready'), midnight / 1000, midnight / 1000);
    assert.deepEqual(exchange(null, midnight - 3000, temp), { wait: 3 });
    const last = won(jobs[jobs.length - 1]);
    assert.deepEqual(exchange(last, midnight + 1, temp).job, plan(day + 1)[0]);
    assert.ok(fs.existsSync(path.join(temp, last.id + '.pending')));
    poll(ctx, midnight + 1, temp);
    assert.ok(fs.existsSync(path.join(temp, last.id + '.done')));
    assert.equal(apply(last, midnight + 1, ctx), 'duplicate');
    assert.equal(apply(won(plan(day + 1)[0]), midnight + 1, ctx), 'counted');
} finally {
    for (const name of fs.readdirSync(temp)) fs.unlinkSync(path.join(temp, name));
    fs.rmdirSync(temp);
}
console.log('bot league passed: 90 schedules, one full day of fixture accounting and restart recovery');
