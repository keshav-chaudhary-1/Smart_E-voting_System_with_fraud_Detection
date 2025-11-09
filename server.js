const express = require('express');
const cors = require('cors');
const path = require('path');
const app = express();

app.use(cors());
app.use(express.json());
app.use(express.static(__dirname));

// System State
const systemState = {
  voters: [],
  candidates: [],
  votes: [],
  fraudAlerts: [],
  loginAttempts: [],
  voterCount: 0,
  candidateCount: 0,
  voteCount: 0,
  fraudAlertCount: 0,
  electionActive: true
};

// Simple hash function
function hashPassword(password) {
  let hash = 5381;
  for (let i = 0; i < password.length; i++) {
    hash = ((hash << 5) + hash) + password.charCodeAt(i);
  }
  return hash.toString();
}

// Initialize voters
function initializeVoters() {
  systemState.voters = [
    { voterId: 'V001', name: 'Keshav Chaudhary', password: hashPassword('pass001'), hasVoted: false, verified: true, isActive: true },
    { voterId: 'V002', name: 'Misha Chauhan', password: hashPassword('pass002'), hasVoted: false, verified: true, isActive: true },
    { voterId: 'V003', name: 'Nitin Chauhan', password: hashPassword('pass003'), hasVoted: false, verified: true, isActive: true },
    { voterId: 'V004', name: 'Aarushi Malik', password: hashPassword('pass004'), hasVoted: false, verified: true, isActive: true }
  ];
  systemState.voterCount = 4;
}

// Initialize candidates
function initializeCandidates() {
  systemState.candidates = [
    { candidateId: 'C001', name: 'Candidate A', party: 'Party Alpha', voteCount: 0, isActive: true },
    { candidateId: 'C002', name: 'Candidate B', party: 'Party Beta', voteCount: 0, isActive: true },
    { candidateId: 'C003', name: 'Candidate C', party: 'Party Gamma', voteCount: 0, isActive: true }
  ];
  systemState.candidateCount = 3;
}

// Find voter by ID
function findVoterById(voterId) {
  return systemState.voters.find(v => v.voterId === voterId);
}

// Find login attempt
function findLoginAttempt(voterId) {
  let attempt = systemState.loginAttempts.find(a => a.voterId === voterId);
  if (!attempt) {
    attempt = { voterId, attemptCount: 0, isLocked: false, lastAttempt: Date.now() };
    systemState.loginAttempts.push(attempt);
  }
  return attempt;
}

// Log fraud alert
function logFraudAlert(type, voterId, severity) {
  const alert = {
    alertId: `FRAUD_${Date.now()}_${Math.floor(Math.random() * 10000)}`,
    type,
    voterId,
    timestamp: Date.now(),
    severity,
    resolved: false,
    notes: ''
  };
  systemState.fraudAlerts.push(alert);
  systemState.fraudAlertCount++;
  console.log(`[FRAUD ALERT] ${type} - Voter: ${voterId} (Severity: ${severity})`);
}

// Verify voter
function verifyVoter(voterId, password) {
  const attempt = findLoginAttempt(voterId);
  
  if (attempt.isLocked) {
    return { success: false, error: 'Account locked due to multiple failed attempts' };
  }
  
  const voter = findVoterById(voterId);
  if (!voter) {
    attempt.attemptCount++;
    attempt.lastAttempt = Date.now();
    if (attempt.attemptCount >= 3) {
      attempt.isLocked = true;
      logFraudAlert('Multiple Failed Login Attempts', voterId, 3);
    }
    return { success: false, error: 'Invalid Voter ID' };
  }
  
  if (!voter.verified) {
    return { success: false, error: 'Voter not verified' };
  }
  
  if (voter.hasVoted) {
    logFraudAlert('Duplicate Vote Attempt', voterId, 3);
    return { success: false, error: 'Voter has already cast their vote' };
  }
  
  const hashedInput = hashPassword(password);
  if (voter.password !== hashedInput) {
    attempt.attemptCount++;
    attempt.lastAttempt = Date.now();
    if (attempt.attemptCount >= 3) {
      attempt.isLocked = true;
      logFraudAlert('Multiple Failed Login Attempts', voterId, 3);
      return { success: false, error: 'Account locked due to multiple failed attempts' };
    }
    return { success: false, error: 'Invalid password' };
  }
  
  attempt.attemptCount = 0;
  attempt.isLocked = false;
  
  return { success: true, voter: { voterId: voter.voterId, name: voter.name } };
}

// Cast vote
function castVote(voterId, candidateId) {
  const voter = findVoterById(voterId);
  if (!voter) {
    return { success: false, error: 'Invalid voter ID' };
  }
  
  if (voter.hasVoted) {
    logFraudAlert('Duplicate Vote Attempt', voterId, 3);
    return { success: false, error: 'Voter has already cast their vote' };
  }
  
  const candidate = systemState.candidates.find(c => c.candidateId === candidateId);
  if (!candidate) {
    return { success: false, error: 'Invalid candidate ID' };
  }
  
  const voteToken = `${voterId}-${candidateId}-${Date.now()}`;
  systemState.votes.push({
    voteToken,
    candidateId,
    timestamp: Date.now(),
    verified: true
  });
  
  systemState.voteCount++;
  candidate.voteCount++;
  voter.hasVoted = true;
  voter.votedAt = Date.now();
  
  return { success: true, message: 'Vote cast successfully' };
}

// Serve the HTML file
app.get('/', (req, res) => {
  res.sendFile(path.join(__dirname, 'index.html'));
});

// API Routes
app.post('/api/voter/login', (req, res) => {
  const { voterId, password } = req.body;
  const result = verifyVoter(voterId, password);
  res.json(result);
});

app.post('/api/admin/login', (req, res) => {
  const { password } = req.body;
  if (password === 'admin123') {
    res.json({ success: true });
  } else {
    res.json({ success: false, error: 'Invalid admin password' });
  }
});

app.get('/api/candidates', (req, res) => {
  res.json(systemState.candidates.filter(c => c.isActive));
});

app.post('/api/vote', (req, res) => {
  const { voterId, candidateId } = req.body;
  const result = castVote(voterId, candidateId);
  res.json(result);
});

app.get('/api/results', (req, res) => {
  const results = systemState.candidates
    .filter(c => c.isActive)
    .map(c => ({
      candidateId: c.candidateId,
      name: c.name,
      party: c.party,
      votes: c.voteCount,
      percentage: systemState.voteCount > 0 ? (c.voteCount / systemState.voteCount * 100).toFixed(2) : 0
    }))
    .sort((a, b) => b.votes - a.votes);
  
  res.json({
    results,
    totalVotes: systemState.voteCount,
    totalVoters: systemState.voterCount
  });
});

app.get('/api/turnout', (req, res) => {
  const votedCount = systemState.voters.filter(v => v.hasVoted).length;
  const turnoutPercentage = systemState.voterCount > 0 ? (votedCount / systemState.voterCount * 100).toFixed(2) : 0;
  
  res.json({
    totalVoters: systemState.voterCount,
    votedCount,
    notVotedCount: systemState.voterCount - votedCount,
    turnoutPercentage
  });
});

app.get('/api/fraud/alerts', (req, res) => {
  res.json(systemState.fraudAlerts);
});

app.get('/api/fraud/statistics', (req, res) => {
  const stats = {
    totalAlerts: systemState.fraudAlertCount,
    resolvedAlerts: systemState.fraudAlerts.filter(a => a.resolved).length,
    highSeverity: systemState.fraudAlerts.filter(a => a.severity === 3).length,
    mediumSeverity: systemState.fraudAlerts.filter(a => a.severity === 2).length,
    lowSeverity: systemState.fraudAlerts.filter(a => a.severity === 1).length
  };
  res.json(stats);
});

// Initialize system
initializeVoters();
initializeCandidates();

const PORT = 3000;
app.listen(PORT, () => {
  console.log(`
╔══════════════════════════════════════════════╗
║   Smart e-Voting System Server Started       ║
╚══════════════════════════════════════════════╝

Server running at: http://localhost:${PORT}
System initialized successfully!
   - Voters registered: ${systemState.voterCount}
   - Candidates registered: ${systemState.candidateCount}



✨ Open http://localhost:${PORT} in your browser to start!
  `);
});