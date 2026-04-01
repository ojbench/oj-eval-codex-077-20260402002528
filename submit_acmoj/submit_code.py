#!/usr/bin/env python3
import argparse
import os
import json
import requests
import sys
from datetime import datetime

def save_id(sub_id):
    try:
        path = '/workspace/submission_ids.log'
        with open(path, 'a') as f:
            f.write(json.dumps({'timestamp': datetime.now().strftime('%Y-%m-%d %H:%M:%S'), 'submission_id': sub_id})+'\n')
        print('Submission ID saved:', sub_id)
    except Exception as e:
        print('Warning: could not save submission id:', e)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--token', default=os.environ.get('ACMOJ_TOKEN'))
    ap.add_argument('--problem-id', type=int, required=True)
    ap.add_argument('--file', required=True)
    ap.add_argument('--language', default='cpp')
    args = ap.parse_args()
    if not args.token:
        print('Missing token')
        sys.exit(1)
    try:
        with open(args.file, 'r', encoding='utf-8') as f:
            code = f.read()
    except Exception as e:
        print('Read error:', e)
        sys.exit(1)
    url = f"https://acm.sjtu.edu.cn/OnlineJudge/api/v1/problem/{args.problem_id}/submit"
    headers = {
        'Authorization': 'Bearer ' + args.token,
        'Content-Type': 'application/x-www-form-urlencoded',
        'User-Agent': 'ACMOJ-Python-Client/simple'
    }
    data = {'language': args.language, 'code': code}
    try:
        resp = requests.post(url, headers=headers, data=data, timeout=15, proxies={'https': None, 'http': None})
        resp.raise_for_status()
        js = resp.json()
    except Exception as e:
        print('API error:', e)
        sys.exit(1)
    if 'id' in js:
        save_id(js['id'])
    print(json.dumps(js))

if __name__ == '__main__':
    main()
