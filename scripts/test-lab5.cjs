// Run from the project root. The token stays in memory and out of the report.
const fs = require('node:fs');
const newman = require('newman');
const token = fs.readFileSync('.env', 'utf8').match(/^IOT_DEVICE_TOKEN=([a-f0-9]+)$/m)?.[1];
if (!token) throw Error('Missing local Lab 5 token.');
const collection = JSON.parse(fs.readFileSync('postman/Lab5.postman_collection.json'));
const base = 'http://127.0.0.1:8000';
if (collection.variable.find(v => v.key === 'baseUrl')?.value !== base ||
    collection.item.some(i => !i.request.url.raw.startsWith('{{baseUrl}}/'))) {
    throw Error('Use the original localhost collection.');
}
newman.run({
    collection,
    environment: { values: [{ key: 'deviceToken', value: token, enabled: true }] },
    timeoutRequest: 5000,
    ignoreRedirects: true
}, (error, summary) => {
    if (error) throw Error('Could not run collection.');
    for (const entry of summary.run.executions) {
        console.log(entry.item.name, entry.response?.code ?? 'No response');
    }
    const { total, failed } = summary.run.stats.assertions;
    console.log(total, 'checks,', failed, 'failed');
    process.exitCode = summary.run.failures.length || total !== 18 ? 1 : 0;
});
