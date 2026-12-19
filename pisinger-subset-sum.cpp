optional<vector<int>> pisinger_restore(
    const vector<int>& a, int K
) {
    int n = a.size();
    if (K == 0) return vector<int>{};
    if (n == 0) return nullopt;

    int D = *max_element(a.begin(), a.end());

    int b = 0, s = 0;
    while (b < n && s + a[b] <= K) {
        s += a[b++];
    }

    vector<bool> used(n, false);
    for (int i = 0; i < b; i++) used[i] = true;

    if (s == K) {
        vector<int> ans(b);
        iota(ans.begin(), ans.end(), 0);
        return ans;
    }
    if (b == n) return nullopt;

    int W = 2 * D + 1;
    vector<int> dp(W, -1);
    dp[s - K + D] = b;

    // prev[i][j]: a[i] を処理した段階での復元情報
    struct Prev {
        int j, id, type;
    };
    vector<vector<Prev>> prev(
        n, vector<Prev>(W, {-1, -1, -1})
    );

    int last = -1;

    for (int i = b; i < n; i++) {
        vector<int> ndp = dp;

        // 維持
        for (int j = 0; j < W; j++) {
            if (dp[j] >= 0)
                prev[i][j] = {j, -1, 0};
        }

        // 追加
        for (int j = 0; j <= D; j++) {
            if (dp[j] < 0) continue;
            int nj = j + a[i];

            if (ndp[nj] < dp[j]) {
                ndp[nj] = dp[j];
                prev[i][nj] = {j, i, 1};
            }
        }

        // 削除
        for (int j = 2 * D; j > D; j--) {
            for (int k = ndp[j] - 1;
                 k >= max(0, dp[j]); k--) {
                int nj = j - a[k];

                if (ndp[nj] < k) {
                    ndp[nj] = k;
                    prev[i][nj] = {j, k, 2};
                }
            }
        }

        dp = move(ndp);
        if (dp[D] >= 0) {
            last = i;
            break;
        }
    }

    if (last == -1) return nullopt;

    // 逆向きに操作をたどる
    int i = last, j = D;

    while (i >= b) {
        auto [pj, id, type] = prev[i][j];

        if (type == 1) used[id] = true;
        if (type == 2) used[id] = false;

        j = pj;

        // 削除は同じ段階内の遷移
        if (type != 2) i--;
    }

    vector<int> ans;
    for (int k = 0; k < n; k++) {
        if (used[k]) ans.push_back(k);
    }
    return ans;
}
