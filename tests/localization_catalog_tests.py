"""Translation coverage and placeholder contracts; no network or model download."""
from collections import Counter
import json
from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]
def load(name): return json.loads((ROOT / 'resources' / name).read_text(encoding='utf8'))
def slots(text): return Counter(re.findall(r'\$?\{(?:language|API_KEY|[0-9])\}', text))

class TurkishCatalogTests(unittest.TestCase):
    def test_ui_and_notifications_keep_coverage_and_placeholders(self):
        for name in ('ui-locales.json', 'message-locales.json'):
            for key, entry in load(name).items():
                with self.subTest(catalog=name, key=key):
                    self.assertIsInstance(entry.get('tr'), str)
                    self.assertTrue(entry['tr'].strip())
                    self.assertEqual(slots(entry['tr']), slots(entry.get('en', key)))
                    if key.endswith(' '): self.assertTrue(entry['tr'].endswith(' '))
                    if key.startswith(' '): self.assertTrue(entry['tr'].startswith(' '))

    def test_usage_format_keeps_numeric_fields(self):
        formats = load('usage-formats.json')
        for source, translated in zip(formats['en'], formats['tr']):
            self.assertEqual(Counter(re.findall(r'\{\w+\}', source)), Counter(re.findall(r'\{\w+\}', translated)))

    def test_preview_keeps_item_links_and_quality_colors(self):
        for sample in load('chat-preview.json'):
            with self.subTest(event=sample['event'], original=sample['original']):
                self.assertTrue(sample['translated_tr'].strip())
                for pattern in (r'\|Hitem:\d+', r'\|c[0-9a-fA-F]{8}', r'\|h', r'\|r'):
                    self.assertEqual(Counter(re.findall(pattern, sample['translated'])),
                                     Counter(re.findall(pattern, sample['translated_tr'])))

    def test_model_direction_is_pinned_and_retains_upstream_terms(self):
        models = {m['pair']: m for m in load('ctranslate2-models.json')['models']}
        for pair in ('en-tr', 'tr-en'):
            model = models[pair]
            self.assertEqual(pair, model['source'] + '-' + model['target'])
            self.assertRegex(model['revision'], r'^[0-9a-f]{40}$')
            for size, digest in model['files'].values():
                self.assertGreater(size, 0)
                self.assertRegex(digest, r'^[0-9a-f]{64}$')
        self.assertEqual(models['en-tr']['original_license'], 'CC-BY-4.0')
        self.assertEqual(models['en-tr']['license'], 'CC-BY-4.0')
        self.assertIsNone(models['en-tr']['original_weight_revision'])

if __name__ == '__main__': unittest.main()
