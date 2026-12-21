"""Portboard checks use temporary fixtures. No game, git writes or live queue."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch
import argparse
import threading
import json
from urllib.request import urlopen, Request
from urllib.error import HTTPError
from http.server import ThreadingHTTPServer
import board
import contextlib
import io

from analysis import alternatives, classification, index
from board import SAVED, gate, search
from claims import TTL, queue
from reports import TARGET, read, strict
from snapshot import base_verified, selected, write


class Tests(unittest.TestCase):
    def setUp(self):
        temp = TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.db = self.root/'claims.db'

    def test_probe_selection(self):
        ledger = """## Modular measurements
E447: int447cs: matrix. int447v: Gamebryo base Win32 image verified.
E422: int422bs and int422v.
E354: Rebuilt 82 independent and 39 scene libraries in int354rni.
## Other work
E500: int500cs and int500v are experimental.
"""
        self.assertEqual(selected('bs', ledger).name, 'int447cs')
        self.assertEqual(selected('rni', ledger).name, 'int447v')
        self.assertTrue(base_verified(Path('int447v'), ledger))
        self.assertFalse(base_verified(Path('int422v'), ledger))
        old = ledger.replace('E447:', 'Draft:').replace('int422v', 'pending')
        self.assertEqual(selected('bs', old).name, 'int422bs')
        self.assertEqual(selected('rni', old).name, 'int354rni')
        self.assertTrue(base_verified(Path('int354rni'), old))
        self.assertFalse(base_verified(Path('int447v'), old))

    def test_exclusion(self):
        def take(owner):
            try:
                queue('claim',db=self.db,owner=owner,task='Check',address='00aabbcc')
                return True
            except ValueError:
                return False
        with ThreadPoolExecutor(4) as pool:
            self.assertEqual(sum(pool.map(take,'abcd')),1)

    def test_expiry_and_normalizing(self):
        def q(action='list',at=0,**data):
            return queue(action,db=self.db,at=at,**data)
        q('claim',owner='one',task='Verify',path='src/A.cpp',address='0x123',symbol='?a')
        for kw in (dict(path='src/a.cpp'),dict(address='00000123'),dict(symbol='?a')):
            with self.assertRaisesRegex(ValueError,'Already claimed'):
                q('claim',owner='two',task='Other',**kw)
        with self.assertRaises(ValueError):
            q('release',owner='two',id=1)
        q('renew',5,owner='one',id=1)
        self.assertEqual(q(at=TTL)[0]['status'],'active')
        self.assertEqual(q(at=TTL+5)[0]['status'],'expired')
        q('claim',TTL+5,owner='two',task='Other',symbol='?a')
        self.assertEqual(q('done',TTL+6,owner='two',id=2)[0]['status'],'done')
        q('claim',TTL+7,owner='two',task='Other',symbol='?a')
        q('release',TTL+8,owner='two',id=3)
        self.assertFalse(any(t['status']=='active' for t in q(at=TTL+9)))

    def report(self,key,names,**kw):
        folder = self.root/key
        report = dict(target=TARGET,mode='strict Windows executable link',root='_WinMain@16',
                      object_count=3,link_input_object_count=3,repeated_units_omitted=0,
                      return_code=1120,image=None,unresolved=names,duplicate_definitions=[])
        report.update(kw)
        write(folder/'report.json',report)
        write(folder/'startup-frontier.json',dict(depth=6,root='_WinMain@16',stops=[]))
        return folder

    def test_gate(self):
        a = self.report('start',['A','B','C'])
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(gate(a,self.report('worse',['D'])),1)
            self.assertEqual(gate(a,self.report('better',['A'])),0)
            with self.assertRaises(ValueError):
                gate(a,self.report('short',['A'],object_count=2))
        for kw in (dict(port_stubs=['fake']),dict(target='x64'),dict(return_code=1),dict(image='bad.exe')):
            with self.assertRaises(ValueError):
                strict(self.report('invalid',['A'],**kw))

    def test_ambiguous_and_data(self):
        idx = index([dict(functions=[],symbols={'?X@@3MA':'011f9460','?Y@@3MA':'011f9460',
                                                '?Z@@3HA':'011f9460','?alias':'00401000'}),
                     dict(functions=[],symbols={'?alias':'00401001'})])
        self.assertEqual(classification('?alias',idx)[0],'Ambiguous')
        self.assertEqual(alternatives('?X@@3MA','Named data',0x11f9460,set(),idx),['?Y@@3MA'])

    def test_filters(self):
        queue = [dict(unique=True, files=['src/t.cpp'], search='0x000abcde',kind='Named data')]
        result = search(queue,group='single',q='ABCDE',path='src/t.cpp')
        self.assertEqual(result['total'],1)
        self.assertNotIn('search',result['items'][0])
        self.assertEqual(search(queue,kind='Same start')['total'],0)

    def test_clean_checkout(self):
        with patch.object(board,'OUT',self.root), patch.object(board,'database',return_value=self.db):
            with ThreadingHTTPServer(('127.0.0.1',0),board.Handler) as server:
                server.board = board.Board(argparse.Namespace())
                worker = threading.Thread(target=server.serve_forever,daemon=True)
                worker.start()
                url = f'http://127.0.0.1:{server.server_port}/api/'
                try:
                    with urlopen(url+'state',timeout=5) as response:
                        state = json.load(response)
                    self.assertTrue(state['saved'])
                    self.assertTrue(state['history'])
                    self.assertFalse(state['claims'])
                    data=json.dumps(dict(owner='test',task='Map',address='1234')).encode()
                    headers={'Content-Type':'application/json','X-Portboard':'1'}
                    with urlopen(Request(url+'claim',data,headers),timeout=5) as r:
                        self.assertEqual(json.load(r)[0]['address'],'0x00001234')
                    foreign = dict(headers,Origin='http://example.org')
                    other = json.dumps(dict(owner='other',task='Other',address='4567')).encode()
                    for payload in (other, b'not json'):
                        with self.assertRaises(HTTPError) as err:
                            urlopen(Request(url+'claim',payload,foreign),timeout=5)
                        self.assertEqual(err.exception.code,403)
                        err.exception.close()
                    with urlopen(url+'state',timeout=5) as response:
                        self.assertEqual([c['owner'] for c in json.load(response)['claims']], ['test'])
                finally:
                    server.shutdown()
                    worker.join()

    def test_export(self):
        saved = read(SAVED)
        rows = saved['history']
        self.assertNotIn('claims',saved)
        self.assertEqual(sum(saved['kinds'].values()),rows[-1]['missing'])
        for before,after in zip(rows,rows[1:]):
            for k,d in after.get('delta',{}).items():
                self.assertEqual(before[k]-len(d['removed'])+len(d['added']),after[k])
        self.assertEqual(len(saved['matrix']['modules']),8)


if __name__=='__main__':
    unittest.main()
