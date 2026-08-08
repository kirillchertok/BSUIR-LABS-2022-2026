import { useState } from 'react';

import { getRandGen } from '@/utils/getRandom';

interface Team {
    name: string;
    rating: number;
}

interface MatchType {
    team1: Team;
    team2: Team;
    win: Team;
}

const TEAMS: string[] = [
    'Manchester City',
    'Arsenal',
    'Liverpool',
    'Aston Villa',
    'Tottenham Hotspur',
    'Chelsea',
    'Newcastle United',
    'Manchester United',
    'West Ham United',
    'Brighton & Hove Albion',
    'Bournemouth',
    'Crystal Palace',
    'Fulham',
    'Wolverhampton Wanderers',
    'Everton',
    'Brentford',
    'Nottingham Forest',
    'Ipswich Town',
    'Southampton',
    'Leicester City',
    'Real Madrid',
    'Barcelona',
    'Atletico Madrid',
    'Sevilla',
    'Valencia',
    'Real Sociedad',
    'Villarreal',
    'Athletic Bilbao',
    'Real Betis',
    'Girona',
    'Inter Milan',
    'Juventus',
    'AC Milan',
    'Napoli',
    'Roma',
    'Lazio',
    'Atalanta',
    'Fiorentina',
    'Bologna',
    'Torino',
    'Bayern Munich',
    'Bayer Leverkusen',
    'Borussia Dortmund',
    'RB Leipzig',
    'Eintracht Frankfurt',
    'Borussia Monchengladbach',
    'Wolfsburg',
    'Hoffenheim',
    'Stuttgart',
    'Werder Bremen',
    'PSG',
    'Marseille',
    'Lyon',
    'Monaco',
    'Lille',
    'Rennes',
    'Nice',
    'Lens',
    'Benfica',
    'Porto',
    'Ajax',
    'PSV',
    'Celtic',
    'Rangers',
];

function shuffleArray<T>(array: T[]): T[] {
    const shuffled = [...array];
    for (let i = shuffled.length - 1; i > 0; i--) {
        const j = Math.floor(Math.random() * (i + 1));
        [shuffled[i], shuffled[j]] = [shuffled[j], shuffled[i]];
    }
    return shuffled;
}

function getTeams(n: number): Team[] {
    if (n > TEAMS.length) {
        const neededDuplicates = n - TEAMS.length;
        const extraTeams = shuffleArray([...TEAMS]).slice(0, neededDuplicates);
        const allTeams = [...TEAMS, ...extraTeams];
        const shuffledNames = shuffleArray(allTeams).slice(0, n);
        return shuffledNames.map(team => ({
            name: team,
            rating: Math.floor(Math.random() * 101),
        }));
    }

    const shuffledNames = shuffleArray([...TEAMS]).slice(0, n);
    return shuffledNames.map(team => ({
        name: team,
        rating: Math.floor(Math.random() * 101),
    }));
}

export const Lab1Task5 = () => {
    const [input, setInput] = useState('');
    const [teams, setTeams] = useState<Team[]>([]);
    const [tours, setTours] = useState<MatchType[][]>([]);
    const [k, setK] = useState<number | null>(null);
    const [output, setOutput] = useState('');
    const [error, setError] = useState<string | null>(null);
    const [showTours, setShowTours] = useState(false);

    const handleGenerateTeams = () => {
        setError(null);
        setOutput('');
        setTours([]);
        setShowTours(false);

        if (!/^[0-9]+$/.test(input)) {
            setError('Please enter a number');
            return;
        }
        const num = parseInt(input);
        if (num <= 0 || num >= 7) {
            setError('Number of tours must be between 1 and 6');
            return;
        }
        setK(num);
        const teamCount = 2 ** num;
        const generated = getTeams(teamCount);
        setTeams(generated);
        setOutput(`Generated ${teamCount} teams. Click "Simulate Matches" to start tournament.`);
    };

    const handleSimulateMatches = () => {
        if (k === null || teams.length === 0) {
            setError('Please generate teams first');
            return;
        }

        let currentTeams = shuffleArray([...teams]);
        const allTours: MatchType[][] = [];

        for (let round = 0; round < k; round++) {
            const matches: MatchType[] = [];
            const nextRoundTeams: Team[] = [];

            for (let j = 0; j < currentTeams.length; j += 2) {
                const team1 = currentTeams[j];
                const team2 = currentTeams[j + 1];

                if (!team2) {
                    nextRoundTeams.push(team1);
                    continue;
                }

                const p1 = team1.rating / (team1.rating + team2.rating);
                const gen = getRandGen([p1, 1 - p1]);
                const result = gen.next().value as boolean[];
                const win = result[0] ? team1 : team2;

                matches.push({ team1, team2, win });
            }

            allTours.push(matches);
            currentTeams = shuffleArray(nextRoundTeams);
        }

        setTours(allTours);
        setOutput('Simulation finished. Tournament results are ready.');
        setShowTours(false);
    };

    const handleShowTours = () => {
        if (k === null) {
            setError('Please generate teams first');
            return;
        }

        if (tours.length === 0) {
            setError('Please simulate matches first');
            return;
        }

        setShowTours(true);
    };

    const handleBack = () => {
        setShowTours(false);
    };

    return (
        <div style={{ minHeight: '400px' }}>
            <h2>Tournament</h2>

            {!showTours ? (
                <>
                    <label>Enter count of tours (1-6)</label>
                    <input
                        value={input}
                        onChange={e => setInput(e.target.value)}
                        placeholder='Enter number 1-6'
                        style={{ marginLeft: '10px' }}
                    />

                    <div style={{ marginTop: '10px' }}>
                        <button
                            onClick={handleGenerateTeams}
                            style={{ marginRight: '10px' }}
                        >
                            Generate Teams
                        </button>
                        <button
                            onClick={handleSimulateMatches}
                            style={{ marginRight: '10px' }}
                        >
                            Simulate Matches
                        </button>
                        <button onClick={handleShowTours}>Show Tours</button>
                    </div>

                    {error && <p style={{ color: 'red', marginTop: '10px' }}>{error}</p>}
                    {output && <p style={{ marginTop: '10px' }}>{output}</p>}
                </>
            ) : (
                <div>
                    <button
                        onClick={handleBack}
                        style={{ marginBottom: '10px' }}
                    >
                        Back to Controls
                    </button>

                    <div
                        style={{
                            maxHeight: '400px',
                            overflowY: 'auto',
                            border: '1px solid #ccc',
                            padding: '10px',
                            backgroundColor: '#f0f8ff',
                            borderRadius: '5px',
                        }}
                    >
                        <div style={{ fontWeight: 'bold', marginBottom: '10px' }}>Results:</div>
                        {tours.map((tour, index) => (
                            <div
                                key={index}
                                style={{ marginBottom: '20px' }}
                            >
                                <h3>Tour {index + 1}</h3>
                                {tour.map((match, matchIndex) => (
                                    <div
                                        key={matchIndex}
                                        style={{ marginBottom: '5px', fontSize: '14px' }}
                                    >
                                        {match.team1.name} ({match.team1.rating}) vs{' '}
                                        {match.team2.name} ({match.team2.rating}) → Winner:{' '}
                                        {match.win.name}
                                    </div>
                                ))}
                            </div>
                        ))}
                    </div>
                </div>
            )}
        </div>
    );
};
