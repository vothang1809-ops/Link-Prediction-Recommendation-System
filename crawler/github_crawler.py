import requests
import time
import os
import sys

INPUT_FILE = '../data/input_url.txt'
OUTPUT_FILE = '../data/edge_list.txt'

GITHUB_TOKEN = 'ghp_xxx_yourtoken'

HEADERS = {'Accept': 'application/vnd.github.v3+json'}

if GITHUB_TOKEN:
    HEADERS['Authorization'] = f'token {GITHUB_TOKEN}'

def extract_username(url):
    return url.strip().rstrip('/').split('/')[-1]

def get_followers(username, max_followers=30):
    url = f'https://api.github.com/users/{username}/followers'
    followers = []
    print(f"[INFO] Fetching followers for target: {username}")
    try:
        response = requests.get(url, headers=HEADERS, params={'per_page': max_followers, 'page': 1})
        if response.status_code == 200:
            data = response.json()
            for item in data:
                followers.append(item['login'])
            print(f"[INFO] Retrieved {len(followers)} followers.")
        else:
            print(f"[WARN] API Error (Followers): Status {response.status_code}")
    except Exception as e:
        print(f"[ERROR] Request failed: {e}")
    return followers

def get_starred_repos(username, max_repos=60):
    url = f'https://api.github.com/users/{username}/starred'
    repos = []
    page = 1
    
    while page <= (max_repos // 30):
        try:
            response = requests.get(url, headers=HEADERS, params={'per_page': 30, 'page': page})
            if response.status_code == 403:
                print(f"\n[WARN] API Rate Limit Exceeded at user: {username}.")
                break
            elif response.status_code != 200:
                break
                
            data = response.json()
            if not data:
                break
                
            for item in data:
                repos.append(item['full_name'])
                
            page += 1
            if not GITHUB_TOKEN:
                time.sleep(0.5) 
        except Exception:
            break
    return repos

def main():
    os.makedirs(os.path.dirname(OUTPUT_FILE), exist_ok=True)
    os.makedirs(os.path.dirname(INPUT_FILE), exist_ok=True)
    
    target_url = input("[INPUT] Enter Target GitHub URL: ").strip()
    if not target_url:
        print("[ERROR] No URL provided. Exiting.")
        sys.exit(1)
        
    with open(INPUT_FILE, 'w', encoding='utf-8') as f:
        f.write(target_url)
        
    target_user = extract_username(target_url)
    followers = get_followers(target_user)
    
    if not followers:
        print("[WARN] Insufficient follower data. Exiting.")
        sys.exit(1)

    users_to_crawl = [target_user] + followers
    edges_count = 0
    total_users = len(users_to_crawl)
    
    print(f"[INFO] Initializing feature extraction for {total_users} users...\n")
    
    with open(OUTPUT_FILE, 'w', encoding='utf-8') as f:
        for i, u in enumerate(users_to_crawl):
            print(f"[PROCESS] [{i+1}/{total_users}] Extracting starred repositories for: {u}")
            
            starred_repos = get_starred_repos(u)
            for repo in starred_repos:
                f.write(f"{u},{repo}\n")
                edges_count += 1
            
            if not GITHUB_TOKEN:
                time.sleep(1)
                
    print(f"\n[SUCCESS] Extraction complete. Generated {edges_count} graph edges.")
    print(f"[INFO] Graph data exported to {OUTPUT_FILE}")

if __name__ == '__main__':
    main()